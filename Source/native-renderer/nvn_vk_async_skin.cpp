#include <thread>
#include <condition_variable>
#include <mutex>
#include "C:/catherine/recomp/Source/imports/timing-audit/perf-2026-11-22/phase_timer.h"
#include "perf-present-capture.h"
// NVN's GPU side on Vulkan (docs/NVN.md, N3): the host device, a VkImage per NVN texture the GPU touches, the
// replay of recorded command lists, and presenting a window texture on the host swapchain.
//
// First version: every submit is recorded into one Vulkan command buffer and waited for (NX_PIPELINED, NX_ASYNC_GPU:
// into a slot's, not waited for, nvn_frames.cpp); image layouts are tracked per image, in submission order. The image
// behind a texture is nvn_image.cpp. On macOS this is MoltenVK: the instance enumerates portability drivers and the
// device enables VK_KHR_portability_subset.
#if !defined(_WIN32)
#include <unistd.h>  // _exit (stdlib.h on Windows)
#endif

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <tuple>
#include <vector>

#include "nvn_vk.h"
#include "nvn_gpu_pick.h"
#include "native_submit_resources.h"
#include "native_texture_bindings.h"
#include "platform.h"
#include "periodic_render_log.h"
#include "C:/catherine/recomp/Source/platform/error_log.h"
#include "C:/catherine/recomp/Source/platform/render_status.h"
#include "catherine_settings_win.h"
#include "catherine_refresh.h"
#include "ultrawide_layout.h"
#include "C:/catherine/recomp/Source/native-renderer/cpu_fallback_modes.h"
#include "C:/catherine/recomp/Source/native-renderer/fullscreen_exclusive.h"

#include <nx/game.h>
#include "C:/catherine/recomp/Source/platform/performance_report.h"

namespace cmdthread86 { bool installed(); }  // perf 2026-11-22
namespace nx::nvn {
namespace replay {void written_wait_async_skin_jobs();}

using namespace nx::vk;


namespace {

std::recursive_mutex g_gpu;  // the whole GPU side: one submitting thread at a time
bool g_ready = false, g_failed = false;
#ifdef _WIN32
exclusive_screen::State g_exclusive;
bool g_surface_capabilities2=false;
#endif
VkInstance g_instance = VK_NULL_HANDLE;
VkPhysicalDevice g_physical = VK_NULL_HANDLE;
VkDevice g_device = VK_NULL_HANDLE;
VkPhysicalDeviceDescriptorBufferPropertiesEXT g_descriptor_props{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_PROPERTIES_EXT};
bool g_descriptor_bytes = false;
VkDeviceAddress g_descriptor_ring = 0;
VkQueue g_queue = VK_NULL_HANDLE;
uint32_t g_family = 0;
VkPhysicalDeviceMemoryProperties g_memory{};
VkCommandPool g_pool = VK_NULL_HANDLE;
VkCommandBuffer g_cb = VK_NULL_HANDLE;
VkFence g_fence = VK_NULL_HANDLE;

VkSurfaceKHR g_surface = VK_NULL_HANDLE;
VkSwapchainKHR g_swapchain = VK_NULL_HANDLE;
unsigned g_sc_presentation=~0u;
std::vector<VkImage> g_sc_images;
VkExtent2D g_sc_extent{};
VkExtent2D g_sc_current{};  // the surface's currentExtent when the swapchain was made (SUBOPTIMAL: did it change?)
VkSurfaceTransformFlagBitsKHR g_sc_transform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
VkFormat g_sc_format = VK_FORMAT_B8G8R8A8_UNORM;
VkSemaphore g_acquired = VK_NULL_HANDLE;
std::vector<VkSemaphore> g_present_ready;
VkBool32 g_depth_clip_control = VK_FALSE;
VkPhysicalDeviceFeatures g_features{};  // the core features enabled (vk_features())
VkDescriptorPool g_descriptors = VK_NULL_HANDLE;

// The per-submit upload buffer (nvn_vk.h): one host-visible buffer, bump-allocated, reset at every submit.
VkBuffer g_upload = VK_NULL_HANDLE;
VkDeviceMemory g_upload_memory = VK_NULL_HANDLE;
uint8_t* g_upload_ptr = nullptr;
uint64_t g_upload_size = 0, g_upload_used = 0;
void make_upload_buffer(uint64_t size);

// Commands the Hades bridge intercepts are not in the generated table: ours are loaded here.
PFN_vkEnumerateInstanceExtensionProperties p_enum_instance_ext = nullptr;
PFN_vkCreateInstance p_create_instance = nullptr;
PFN_vkEnumeratePhysicalDevices p_enum_physical = nullptr;
PFN_vkCreateDevice p_create_device = nullptr;

}  // namespace

// A lost device means the GPU hung (a shader looping for ever): the process ends at once. Submitting more work, or
// waiting, keeps the GPU stuck, and on macOS that froze WindowServer and restarted the machine.
[[noreturn]] void gpu_hung(const char* why) {
    CATHERINE_FATAL("GPU", "GPU device lost or timed out: %s", why);
    log("nvn/vk: GPU hang (%s): stopping", why);
    std::fprintf(stderr, "nvn/vk: GPU hang (%s): stopping\n", why);
    _exit(4);
}

namespace {

bool check(VkResult r, const char* what) {
    if (r >= 0) return true;
    CATHERINE_ERROR("Vulkan", "%s failed (VkResult %d)", what, int(r));
    log("nvn/vk: %s failed (%d)", what, int(r));
    if (r == VK_ERROR_DEVICE_LOST) gpu_hung(what);
    return false;
}

bool has_extension(const std::vector<VkExtensionProperties>& list, const char* name) {
    for (auto& e : list)
        if (std::strcmp(e.extensionName, name) == 0) return true;
    return false;
}

void* g_gipa = nullptr;  // vkGetInstanceProcAddr, for surfaces made later (make_surface)
// Keep the 1.2.2 loader dispatch path for MAKO, even when frame generation
// is set to zero. Query the layers active on this instance, since a layer
// installed on disk may be disabled for this game.
bool use_device_entry_points() {
    if (const char* value = std::getenv("CATHERINE_VK_DEVICE_ENTRY"))
        return std::strcmp(value, "0") != 0;
#ifdef __linux__
    auto enumerate = p_vkEnumerateDeviceLayerProperties;
    uint32_t count = 0;
    if (enumerate && enumerate(g_physical, &count, nullptr) == VK_SUCCESS && count) {
        std::vector<VkLayerProperties> layers(count);
        if (enumerate(g_physical, &count, layers.data()) == VK_SUCCESS) {
            for (uint32_t i = 0; i < count; ++i) {
                const char* name = layers[i].layerName;
                if (!std::strcmp(name, "VK_LAYER_MAKO_render") ||
                    !std::strcmp(name, "VK_LAYER_MAKO_spatial_scaling")) {
                    log("nvn/vk: %s active, using instance entry points", name);
                    return false;
                }
            }
        }
    }
#endif
    return true;
}

bool make_surface();

bool init() {
    if (g_ready || g_failed) return g_ready;
    g_failed = true;  // until everything below succeeds
    auto gipa = reinterpret_cast<PFN_vkGetInstanceProcAddr>(plat::vulkan_get_instance_proc_addr());
    if (!gipa) {
        CATHERINE_ERROR("Renderer", "The Vulkan loader is unavailable");
        log("nvn/vk: no Vulkan loader");
        return false;
    }
    for (size_t k = 0; k < g_entry_count; k++) *g_entries[k].pfn = gipa(nullptr, g_entries[k].name);
    p_enum_instance_ext = reinterpret_cast<PFN_vkEnumerateInstanceExtensionProperties>(
        gipa(nullptr, "vkEnumerateInstanceExtensionProperties"));
    p_create_instance = reinterpret_cast<PFN_vkCreateInstance>(gipa(nullptr, "vkCreateInstance"));

    uint32_t n = 0;
    p_enum_instance_ext(nullptr, &n, nullptr);
    std::vector<VkExtensionProperties> iext(n);
    p_enum_instance_ext(nullptr, &n, iext.data());
    std::vector<const char*> exts = {VK_KHR_SURFACE_EXTENSION_NAME, plat::vulkan_surface_extension()};
    VkInstanceCreateInfo ici{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
#ifdef _WIN32
    g_surface_capabilities2=has_extension(iext,VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME);
    if(g_surface_capabilities2)exts.push_back(VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME);
#endif
    if (has_extension(iext, "VK_KHR_portability_enumeration")) {
        exts.push_back("VK_KHR_portability_enumeration");
        ici.flags |= 0x00000001;  // VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR
    }
    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};
    app.pApplicationName = nx::game::kInfo.title;
    app.apiVersion = VK_API_VERSION_1_3;
    ici.pApplicationInfo = &app;
    ici.enabledExtensionCount = uint32_t(exts.size());
    ici.ppEnabledExtensionNames = exts.data();
    if (!check(p_create_instance(&ici, nullptr, &g_instance), "vkCreateInstance")) return false;
    for (size_t k = 0; k < g_entry_count; k++)
        if (auto p = gipa(g_instance, g_entries[k].name)) *g_entries[k].pfn = p;
    p_enum_physical = reinterpret_cast<PFN_vkEnumeratePhysicalDevices>(gipa(g_instance, "vkEnumeratePhysicalDevices"));
    p_create_device = reinterpret_cast<PFN_vkCreateDevice>(gipa(g_instance, "vkCreateDevice"));

    n = 0;
    p_enum_physical(g_instance, &n, nullptr);
    std::vector<VkPhysicalDevice> gpus(n);
    p_enum_physical(g_instance, &n, gpus.data());
    gpus.resize(n);
    const auto preferred = pick_physical_device(gpus);  // NX_GPU, default: the first discrete GPU (nvn_gpu_pick.cpp)
    if (!preferred) {
        CATHERINE_ERROR("Renderer", "No usable Vulkan GPU was found");
        log("nvn/vk: no GPU");
        return false;
    }
    g_gipa = reinterpret_cast<void*>(gipa);
    const auto requested_int=[](const char* name) {const auto* value=std::getenv(name);return value?std::atoi(value):0;};
    if (desktop_cpu_fallback_required() &&
        (std::getenv("NX_COMPUTE_SEPARATE") || requested_int("NX_SUBMIT_CHUNK_DRAWS")>0 ||
         (requested_int("NX_PIPELINED")>0 && requested_int("NX_ASYNC_GPU")<=0) ||
         (std::getenv("NX_CPU_ASYNC") && requested_int("NX_CPU_ASYNC")!=1))) {
        CATHERINE_ERROR("Renderer compatibility", "Incompatible experimental compute/submission settings were overridden to keep CPU skinning and morph fallback available");
    }
    const bool initialized = try_gpu_candidates(gpus, preferred, [&](VkPhysicalDevice candidate) {
    g_physical = candidate;
    g_device = VK_NULL_HANDLE;
    g_descriptor_bytes = false;
    VkPhysicalDeviceProperties props{};
    p_vkGetPhysicalDeviceProperties(g_physical, &props);
    char diagnostic_gpu[1536];
    std::snprintf(diagnostic_gpu,sizeof diagnostic_gpu,
        "%s; vendor 0x%x device 0x%x; Vulkan %u.%u.%u; driver raw 0x%08x",
        props.deviceName,props.vendorID,props.deviceID,VK_API_VERSION_MAJOR(props.apiVersion),
        VK_API_VERSION_MINOR(props.apiVersion),VK_API_VERSION_PATCH(props.apiVersion),props.driverVersion);
    // NVIDIA documents its own packed version encoding. Other vendors retain
    // their exact raw ID and the human-readable Vulkan driver properties below.
    if(props.vendorID==0x10de){
        const size_t used=std::strlen(diagnostic_gpu);
        std::snprintf(diagnostic_gpu+used,sizeof diagnostic_gpu-used,"; NVIDIA driver %u.%u.%u.%u",
            props.driverVersion>>22,(props.driverVersion>>14)&255,(props.driverVersion>>6)&255,props.driverVersion&63);
    }
    catherine_error_gpu(diagnostic_gpu);
    std::snprintf(catherine::profile::device,sizeof catherine::profile::device,"%s",diagnostic_gpu);
    catherine::profile::driver_info[0]=0;
    p_vkGetPhysicalDeviceMemoryProperties(g_physical, &g_memory);
    catherine::profile::local_heap=0;
    for(uint32_t i=0;i<g_memory.memoryHeapCount;++i)
        if(g_memory.memoryHeaps[i].flags&VK_MEMORY_HEAP_DEVICE_LOCAL_BIT)
            catherine::profile::local_heap+=g_memory.memoryHeaps[i].size;
    if (props.apiVersion < VK_API_VERSION_1_3) {
        CATHERINE_ERROR("Renderer", "GPU %s lacks required Vulkan 1.3; trying another adapter", props.deviceName);
        return false;
    }
    if (!make_surface()) return false;

    p_vkGetPhysicalDeviceQueueFamilyProperties(g_physical, &n, nullptr);
    std::vector<VkQueueFamilyProperties> families(n);
    p_vkGetPhysicalDeviceQueueFamilyProperties(g_physical, &n, families.data());
    g_family = UINT32_MAX;
    for (uint32_t k = 0; k < n; k++) {
        VkBool32 present = VK_FALSE;
        p_vkGetPhysicalDeviceSurfaceSupportKHR(g_physical, k, g_surface, &present);
        if ((families[k].queueFlags & (VK_QUEUE_GRAPHICS_BIT|VK_QUEUE_COMPUTE_BIT)) == (VK_QUEUE_GRAPHICS_BIT|VK_QUEUE_COMPUTE_BIT) && present) {
            g_family = k;
            break;
        }
    }
    if (g_family == UINT32_MAX) {
        CATHERINE_ERROR("Renderer", "No queue supports both graphics and presentation");
        log("nvn/vk: no graphics + present queue");
        return false;
    }

    p_vkEnumerateDeviceExtensionProperties(g_physical, nullptr, &n, nullptr);
    std::vector<VkExtensionProperties> dext(n);
    p_vkEnumerateDeviceExtensionProperties(g_physical, nullptr, &n, dext.data());
    if(props.apiVersion>=VK_API_VERSION_1_2||has_extension(dext,VK_KHR_DRIVER_PROPERTIES_EXTENSION_NAME)){
        auto get_properties=reinterpret_cast<PFN_vkGetPhysicalDeviceProperties2>(gipa(g_instance,"vkGetPhysicalDeviceProperties2"));
        if(get_properties){
            VkPhysicalDeviceDriverProperties driver{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES};
            VkPhysicalDeviceProperties2 properties{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};properties.pNext=&driver;
            get_properties(g_physical,&properties);
            char complete[2048];std::snprintf(complete,sizeof complete,"%s; driver %s; %s",diagnostic_gpu,driver.driverName,driver.driverInfo);
            catherine_error_gpu(complete);
            std::snprintf(catherine::profile::driver_info,sizeof catherine::profile::driver_info,"%s %s",driver.driverName,driver.driverInfo);
        }
    }
    if (!has_extension(dext,VK_KHR_SWAPCHAIN_EXTENSION_NAME)) {
        CATHERINE_ERROR("Renderer", "GPU %s has no swapchain support; trying another adapter",props.deviceName);
        return false;
    }
    std::vector<const char*> dexts = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};
#ifdef _WIN32
    g_exclusive.enabled=g_surface_capabilities2&&has_extension(dext,VK_EXT_FULL_SCREEN_EXCLUSIVE_EXTENSION_NAME);
    if(g_exclusive.enabled)dexts.push_back(VK_EXT_FULL_SCREEN_EXCLUSIVE_EXTENSION_NAME);
#endif
    // Features: everything core the GPU has, dynamic rendering (1.3), 8-bit indices (NVN has them), clip-space
    // depth -1..1 (NVN's default depth mode, what Wonder uses), and on MoltenVK the portability subset's own
    // features, which must be enabled to be used.
    VkPhysicalDeviceFeatures2 features{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
    VkPhysicalDeviceVulkan11Features f11{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES};
    VkPhysicalDeviceFragmentShaderInterlockFeaturesEXT interlock{
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADER_INTERLOCK_FEATURES_EXT};
    VkPhysicalDeviceVulkan13Features f13{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES};
    VkPhysicalDeviceIndexTypeUint8FeaturesEXT fu8{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_INDEX_TYPE_UINT8_FEATURES_EXT};
    VkPhysicalDeviceDepthClipControlFeaturesEXT fclip{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLIP_CONTROL_FEATURES_EXT};
    struct {  // VkPhysicalDevicePortabilitySubsetFeaturesKHR, without its header (beta extensions)
        VkStructureType sType = VkStructureType(1000163000);
        void* pNext = nullptr;
        VkBool32 fields[15] = {};
    } fport;
    features.pNext = &f11;
    f11.pNext = &f13;
    void** tail = &f13.pNext;
    VkPhysicalDeviceTimelineSemaphoreFeatures ftimeline{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_FEATURES};
    if (frame_timeline_requested() && props.apiVersion >= VK_API_VERSION_1_2 && p_vkWaitSemaphores) {
        *tail = &ftimeline;
        tail = &ftimeline.pNext;
    }
    if (has_extension(dext, VK_EXT_FRAGMENT_SHADER_INTERLOCK_EXTENSION_NAME)) {
        dexts.push_back(VK_EXT_FRAGMENT_SHADER_INTERLOCK_EXTENSION_NAME);
        *tail = &interlock, tail = &interlock.pNext;
    }
    if (has_extension(dext, "VK_EXT_index_type_uint8")) {
        dexts.push_back("VK_EXT_index_type_uint8");
        *tail = &fu8, tail = &fu8.pNext;
    }
    if (has_extension(dext, "VK_EXT_depth_clip_control")) {
        dexts.push_back("VK_EXT_depth_clip_control");
        *tail = &fclip, tail = &fclip.pNext;
    }
    if (has_extension(dext, "VK_KHR_portability_subset")) {
        dexts.push_back("VK_KHR_portability_subset");
        *tail = &fport, tail = &fport.pNext;
    }
    VkPhysicalDeviceDescriptorBufferFeaturesEXT db{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_FEATURES_EXT};
    VkPhysicalDeviceBufferDeviceAddressFeatures bda{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES};
    const char* db_env = std::getenv("NX_DESCRIPTOR_BUFFER");
    const bool want_db = db_env && db_env[0] == '1' && props.apiVersion >= VK_API_VERSION_1_3 &&
                         p_vkGetPhysicalDeviceProperties2 && p_vkGetDescriptorEXT &&
                         p_vkGetDescriptorSetLayoutBindingOffsetEXT && p_vkGetDescriptorSetLayoutSizeEXT &&
                         p_vkCmdBindDescriptorBuffersEXT && p_vkCmdSetDescriptorBufferOffsetsEXT && p_vkGetBufferDeviceAddress &&
                         has_extension(dext, VK_EXT_DESCRIPTOR_BUFFER_EXTENSION_NAME);
    if (want_db) {
        *tail = &db;
        db.pNext = &bda;
    }
    p_vkGetPhysicalDeviceFeatures2(g_physical, &features);
    if (!f13.dynamicRendering) {
        CATHERINE_ERROR("Renderer", "GPU %s has no dynamic rendering support; trying another adapter",props.deviceName);
        return false;
    }
    if (want_db) {
        VkPhysicalDeviceProperties2 more{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, &g_descriptor_props};
        p_vkGetPhysicalDeviceProperties2(g_physical, &more);
        const auto& p = g_descriptor_props;
        constexpr uint64_t ring_bytes = 256ull << 20;
        g_descriptor_bytes = db.descriptorBuffer && bda.bufferDeviceAddress && f13.synchronization2 &&
                             p.combinedImageSamplerDescriptorSingleArray && p.descriptorBufferOffsetAlignment &&
                             p.maxDescriptorBufferBindings && p.maxResourceDescriptorBufferBindings &&
                             p.maxSamplerDescriptorBufferBindings &&
                             p.maxResourceDescriptorBufferRange >= ring_bytes && p.maxSamplerDescriptorBufferRange >= ring_bytes &&
                             p.descriptorBufferAddressSpaceSize >= ring_bytes;
        if (g_descriptor_bytes) {
            db.descriptorBufferCaptureReplay = VK_FALSE;
            db.descriptorBufferImageLayoutIgnored = VK_FALSE;
            db.descriptorBufferPushDescriptors = VK_FALSE;
            bda.bufferDeviceAddressCaptureReplay = VK_FALSE;
            bda.bufferDeviceAddressMultiDevice = VK_FALSE;
            dexts.push_back(VK_EXT_DESCRIPTOR_BUFFER_EXTENSION_NAME);
        } else {
            *tail = nullptr;
        }
    }
    g_depth_clip_control = fclip.depthClipControl;
    g_features = features.features;
    // NX_ASTC_DECODE=1|linear|srgb: the CPU decoder even where the GPU has ASTC (to compare the two on one GPU).
    set_astc_native(g_features.textureCompressionASTC_LDR);
    log("nvn/vk: ASTC %s", astc_native() ? "native" : "decoded to RGBA8 at upload (no textureCompressionASTC_LDR)");
    log("nvn/vk: depthClamp %u, depthBiasClamp %u, depthBounds %u, depth clip control %u (extension %u)",
        g_features.depthClamp, g_features.depthBiasClamp, g_features.depthBounds, g_depth_clip_control,
        has_extension(dext, "VK_EXT_depth_clip_control") ? 1u : 0u);
    log("nvn/vk: portability: format reinterpretation %u, format swizzle %u", fport.fields[2], fport.fields[3]);
    log_device_caps(g_physical, dext);  // nvn_caps.cpp
    float prio = 1.0f;
    VkDeviceQueueCreateInfo qci{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
    qci.queueFamilyIndex = g_family;
    qci.queueCount = 1;
    qci.pQueuePriorities = &prio;
    VkDeviceCreateInfo dci{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
    dci.queueCreateInfoCount = 1;
    dci.pQueueCreateInfos = &qci;
    dci.enabledExtensionCount = uint32_t(dexts.size());
    dci.ppEnabledExtensionNames = dexts.data();
    dci.pNext = &features;
    VkResult device_result = p_create_device(g_physical, &dci, nullptr, &g_device);
    if (ftimeline.timelineSemaphore && (device_result == VK_ERROR_FEATURE_NOT_PRESENT ||
                                         device_result == VK_ERROR_EXTENSION_NOT_PRESENT)) {
        // Preserve every other feature and the descriptor fallback's link when removing this one.
        f13.pNext = ftimeline.pNext;
        if (tail == &ftimeline.pNext) tail = &f13.pNext;
        ftimeline.timelineSemaphore = VK_FALSE;
        log("nvn/vk: timeline device setup failed, using submit fences");
        device_result = p_create_device(g_physical, &dci, nullptr, &g_device);
    }
    if (g_descriptor_bytes && (device_result == VK_ERROR_FEATURE_NOT_PRESENT ||
                               device_result == VK_ERROR_EXTENSION_NOT_PRESENT)) {
        g_descriptor_bytes = false;
        *tail = nullptr;
        dexts.pop_back();
        dci.enabledExtensionCount = uint32_t(dexts.size());
        log("nvn/vk: descriptor buffer device setup failed, using descriptor sets");
        device_result = p_create_device(g_physical, &dci, nullptr, &g_device);
    }
#ifdef _WIN32
    if(device_result!=VK_SUCCESS&&g_exclusive.enabled){
        dexts.erase(std::remove_if(dexts.begin(),dexts.end(),[](const char* name){return !std::strcmp(name,VK_EXT_FULL_SCREEN_EXCLUSIVE_EXTENSION_NAME);}),dexts.end());
        dci.enabledExtensionCount=uint32_t(dexts.size());dci.ppEnabledExtensionNames=dexts.data();g_exclusive.enabled=false;
        device_result=p_create_device(g_physical,&dci,nullptr,&g_device);
    }
#endif
    if (device_result != VK_SUCCESS) {
        CATHERINE_ERROR("Renderer", "GPU %s logical device initialization failed (VkResult %d); trying another adapter",props.deviceName,int(device_result));
        g_device = VK_NULL_HANDLE;
        return false;
    }
    // Resolve device commands once through the active device, retaining loader
    // fallbacks for instance commands and commands this device does not expose.
    // These entry points still include enabled Vulkan layers.
    {
        auto gdpa = use_device_entry_points()
            ? reinterpret_cast<PFN_vkGetDeviceProcAddr>(gipa(g_instance, "vkGetDeviceProcAddr"))
            : nullptr;
        if (gdpa) {
            for(size_t k=0;k<g_entry_count;++k)
                if(auto p=gipa(g_instance,g_entries[k].name))*g_entries[k].pfn=p;
            size_t replaced=0;
            for(size_t k=0;k<g_entry_count;++k)
                if(auto p=gdpa(g_device,g_entries[k].name)){*g_entries[k].pfn=p;++replaced;}
            log("nvn/vk: %zu device commands use device entry points",replaced);
        }
    }
#ifdef _WIN32
    if(g_exclusive.enabled){
        auto gdpa=reinterpret_cast<PFN_vkGetDeviceProcAddr>(gipa(g_instance,"vkGetDeviceProcAddr"));
        g_exclusive.capabilities=reinterpret_cast<PFN_vkGetPhysicalDeviceSurfaceCapabilities2KHR>(gipa(g_instance,"vkGetPhysicalDeviceSurfaceCapabilities2KHR"));
        g_exclusive.present_modes=reinterpret_cast<PFN_vkGetPhysicalDeviceSurfacePresentModes2EXT>(gipa(g_instance,"vkGetPhysicalDeviceSurfacePresentModes2EXT"));
        if(gdpa){
            g_exclusive.acquire=reinterpret_cast<PFN_vkAcquireFullScreenExclusiveModeEXT>(gdpa(g_device,"vkAcquireFullScreenExclusiveModeEXT"));
            g_exclusive.release=reinterpret_cast<PFN_vkReleaseFullScreenExclusiveModeEXT>(gdpa(g_device,"vkReleaseFullScreenExclusiveModeEXT"));
        }
    }
#endif
    init_msaa_caps();
    p_vkGetDeviceQueue(g_device, g_family, 0, &g_queue);

    VkCommandPoolCreateInfo pci{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
    pci.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    pci.queueFamilyIndex = g_family;
    p_vkCreateCommandPool(g_device, &pci, nullptr, &g_pool);
    VkCommandBufferAllocateInfo cai{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
    cai.commandPool = g_pool;
    cai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    cai.commandBufferCount = 1;
    p_vkAllocateCommandBuffers(g_device, &cai, &g_cb);
    VkFenceCreateInfo fci{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    p_vkCreateFence(g_device, &fci, nullptr, &g_fence);
    VkSemaphoreCreateInfo sci{VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
    p_vkCreateSemaphore(g_device, &sci, nullptr, &g_acquired);

    // A busy submit reached 67 MB (uniforms padded to 4 KB, storage to 64 KB). Android: 128 MB, half, for an 8 GB
    // phone (docs/nvn/android-perf/MEMORY.md: the phone never filled it; big uploads have staging buffers, #72).
#if defined(__ANDROID__)
    make_upload_buffer(128ull << 20);
#else
    make_upload_buffer(256ull << 20);
#endif
    if (async_gpu()) {
        frame_init(g_pool, g_family, g_upload, g_upload_ptr, g_upload_size);  // the upload buffer: the slots' ring
        if (ftimeline.timelineSemaphore)
            frame_init_timeline();
        else if (frame_timeline_requested())
            log("nvn/vk: timeline SyncWait unavailable on this device");
    } else {
        g_descriptors = make_descriptor_pool();
    }
    log("nvn/vk: %s, Vulkan %u.%u, queue family %u", props.deviceName, VK_API_VERSION_MAJOR(props.apiVersion),
        VK_API_VERSION_MINOR(props.apiVersion), g_family);
    catherine::render_status::initialized.store(true,std::memory_order_release);
    g_failed = false;
    g_ready = true;
    return true;
    });
    if (!initialized) CATHERINE_ERROR("Renderer", "No Vulkan adapter could initialize the required renderer capabilities");
    return initialized;
}

// The window's surface, and the swapchain format from what the surface offers: B8G8R8A8_UNORM (the Mac), else
// R8G8B8A8_UNORM (Android surfaces offer no BGRA: a swapchain made with it showed nothing on a Galaxy S23), else the
// first. A new Android window (the app back from home or the lock screen) needs a new surface (gpu_present).
void* g_window = nullptr;
uint64_t g_window_gen = 0;
bool make_surface() {
    if (g_surface) p_vkDestroySurfaceKHR(g_instance, g_surface, nullptr);
    if (g_window) plat::release_window(g_window);
    g_surface = VK_NULL_HANDLE;
    g_window = plat::create_window();  // waits for a window (Android); the generation is read once it is there
    g_window_gen = plat::window_generation();
    uint64_t surface = 0;
    if (!check(VkResult(plat::vulkan_create_surface(g_instance, g_window, &surface, g_gipa)), "surface")) return false;
    g_surface = reinterpret_cast<VkSurfaceKHR>(surface);
    uint32_t n = 0;
    p_vkGetPhysicalDeviceSurfaceFormatsKHR(g_physical, g_surface, &n, nullptr);
    std::vector<VkSurfaceFormatKHR> formats(n);
    p_vkGetPhysicalDeviceSurfaceFormatsKHR(g_physical, g_surface, &n, formats.data());
    auto offered = [&](VkFormat f) {
        for (const VkSurfaceFormatKHR& x : formats)
            if (x.format == f) return true;
        return false;
    };
    g_sc_format = offered(VK_FORMAT_B8G8R8A8_UNORM)   ? VK_FORMAT_B8G8R8A8_UNORM
                  : offered(VK_FORMAT_R8G8B8A8_UNORM) ? VK_FORMAT_R8G8B8A8_UNORM
                  : n                                  ? formats[0].format
                                                       : VK_FORMAT_B8G8R8A8_UNORM;
    log("nvn/vk: surface: %u formats offered, swapchain format %d", n, int(g_sc_format));
    return true;
}

void release_swapchain() {
    if (!g_swapchain) return;
    if (async_gpu()) frame_wait_all();
    p_vkDeviceWaitIdle(g_device);
    present_pass_release();
#ifdef _WIN32
    g_exclusive.relinquish(g_device,g_swapchain);
    g_exclusive.created=false;
#endif
    p_vkDestroySwapchainKHR(g_device, g_swapchain, nullptr);
    g_swapchain = VK_NULL_HANDLE;
    for (VkSemaphore semaphore : g_present_ready)
        if (semaphore) p_vkDestroySemaphore(g_device, semaphore, nullptr);
    g_present_ready.clear();
}

bool make_swapchain(bool borderless_fallback=false) {
    release_swapchain();
    VkSurfaceCapabilitiesKHR caps{};
    if (!check(p_vkGetPhysicalDeviceSurfaceCapabilitiesKHR(g_physical, g_surface, &caps),
               "vkGetPhysicalDeviceSurfaceCapabilitiesKHR")) return false;
#ifdef _WIN32
    g_exclusive.prepare(g_physical,g_surface,static_cast<HWND>(g_window),caps,!borderless_fallback&&IsWindowVisible(static_cast<HWND>(g_window)));
#endif
    VkExtent2D extent = caps.currentExtent;
    if (extent.width == UINT32_MAX) {
        uint32_t w = 0, h = 0;
        plat::window_size(w, h);
        extent = {w ? w : 1280, h ? h : 720};
    }
    if (!extent.width || !extent.height) return false;  // minimized
    VkSwapchainCreateInfoKHR ci{VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR};
    ci.surface = g_surface;
    const auto settings = catherine::active_graphics_settings();
    ci.minImageCount = std::max(caps.minImageCount, settings.triple_buffering ? 3u : 2u);
    if (caps.maxImageCount) ci.minImageCount = std::min(ci.minImageCount, caps.maxImageCount);
    ci.imageFormat = g_sc_format;
    ci.imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
    ci.imageExtent = extent;
    ci.imageArrayLayers = 1;
    ci.imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    ci.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    ci.preTransform = caps.currentTransform;
    // The present pass (nvn_present.cpp) draws the picture pre-rotated: the images are in the display's own
    // orientation (portrait on a phone held sideways). Without it the images stay upright (the Mac: identity).
    bool sideways = caps.currentTransform & (VK_SURFACE_TRANSFORM_ROTATE_90_BIT_KHR | VK_SURFACE_TRANSFORM_ROTATE_270_BIT_KHR);
    bool pass = present_pass_wanted() && !present_pass_failed();
    g_sc_current = caps.currentExtent;
    if (pass && sideways && extent.width > extent.height) std::swap(extent.width, extent.height);
    if (!pass && (caps.supportedTransforms & VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR))
        ci.preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
    // Some drivers report maxImageExtent in the other orientation: the larger side bounds both.
    uint32_t most = std::max(caps.maxImageExtent.width, caps.maxImageExtent.height);
    if (most) extent.width = std::min(extent.width, most), extent.height = std::min(extent.height, most);
    ci.imageExtent = extent;
    ci.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    if (!(caps.supportedCompositeAlpha & ci.compositeAlpha))
        for (VkCompositeAlphaFlagBitsKHR a : {VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR, VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR,
                                              VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR})
            if (caps.supportedCompositeAlpha & a) {
                ci.compositeAlpha = a;
                break;
            }
    log("nvn/vk: surface %ux%u (current %ux%u), transform %u of %#x, composite alpha %#x of %#x, usage %#x",
        extent.width, extent.height, caps.currentExtent.width, caps.currentExtent.height, unsigned(caps.currentTransform),
        caps.supportedTransforms, unsigned(ci.compositeAlpha), caps.supportedCompositeAlpha,
        caps.supportedUsageFlags);
    // FIFO synchronizes presentation with the display. With VSync disabled prefer
    // IMMEDIATE; retain MAILBOX/FIFO as fallbacks for surfaces without that mode.
    // The existing NX_FIFO diagnostic override still forces FIFO.
    ci.presentMode = VK_PRESENT_MODE_FIFO_KHR;
    uint32_t modes_n = 0;
#ifdef _WIN32
    if(!g_exclusive.modes(g_physical,g_surface,&modes_n,nullptr))
#endif
    p_vkGetPhysicalDeviceSurfacePresentModesKHR(g_physical, g_surface, &modes_n, nullptr);
    std::vector<VkPresentModeKHR> modes(modes_n);
#ifdef _WIN32
    if(!g_exclusive.modes(g_physical,g_surface,&modes_n,modes.data()))
#endif
    p_vkGetPhysicalDeviceSurfacePresentModesKHR(g_physical, g_surface, &modes_n, modes.data());
    auto has = [&](VkPresentModeKHR m) { return std::find(modes.begin(), modes.end(), m) != modes.end(); };
    if (!settings.vsync && !std::getenv("NX_FIFO")) {
        if (has(VK_PRESENT_MODE_IMMEDIATE_KHR))
            ci.presentMode = VK_PRESENT_MODE_IMMEDIATE_KHR;
        else if (has(VK_PRESENT_MODE_MAILBOX_KHR))
            ci.presentMode = VK_PRESENT_MODE_MAILBOX_KHR;
    }
    static const char* const mode_names[] = {"IMMEDIATE", "MAILBOX", "FIFO", "FIFO_RELAXED"};
    log("nvn/vk: present mode %s (%u modes offered), VSync=%s, TripleBuffering=%s, requested images=%u",
        ci.presentMode <= 3 ? mode_names[ci.presentMode] : "?", modes_n,
        settings.vsync ? "true" : "false", settings.triple_buffering ? "true" : "false", ci.minImageCount);
    ci.clipped = VK_TRUE;
#ifdef _WIN32
    g_exclusive.configure(ci);
#endif
    const VkResult made=p_vkCreateSwapchainKHR(g_device, &ci, nullptr, &g_swapchain);
#ifdef _WIN32
    if(made!=VK_SUCCESS&&g_exclusive.created){
        g_exclusive.fail("exclusive swapchain creation",made);
        return make_swapchain(true);
    }
#endif
    if (!check(made, "vkCreateSwapchainKHR")) return false;
    g_sc_presentation=unsigned(settings.vsync)|(unsigned(settings.triple_buffering)<<1);
    uint32_t n = 0;
    p_vkGetSwapchainImagesKHR(g_device, g_swapchain, &n, nullptr);
    g_sc_images.resize(n);
    p_vkGetSwapchainImagesKHR(g_device, g_swapchain, &n, g_sc_images.data());
    g_sc_extent = extent;
    g_sc_transform = ci.preTransform;
    // Acquiring this image again proves presentation has finished with its wait semaphore.
    g_present_ready.resize(n, VK_NULL_HANDLE);
    VkSemaphoreCreateInfo sci{VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
    for (VkSemaphore& semaphore : g_present_ready) {
        if (!check(p_vkCreateSemaphore(g_device, &sci, nullptr, &semaphore), "present semaphore")) {
            release_swapchain();
            return false;
        }
    }
    bool drawn = pass && present_pass_targets(g_sc_format, g_sc_images, extent, ci.preTransform);
    if (pass && !drawn && present_pass_failed()) {  // the pass is out: an upright swapchain for the blit
        log("nvn/vk: present pass failed: swapchain made again for the blit");
        return make_swapchain();
    }
    catherine::render_status::window_extent.store((uint64_t(extent.width)<<32)|extent.height,std::memory_order_release);
    log("nvn/vk: swapchain %ux%u, %u images, transform %u, %s", extent.width, extent.height, n,
        unsigned(ci.preTransform), drawn ? "drawn by the present pass" : "blitted");
    return true;
}

}  // namespace

std::recursive_mutex& gpu_lock() { return g_gpu; }
VkDevice vk_device() { return g_device; }
const VkPhysicalDeviceDescriptorBufferPropertiesEXT* descriptor_buffer_properties() {
    return g_descriptor_ring ? &g_descriptor_props : nullptr;
}
VkDeviceAddress descriptor_ring_address() { return g_descriptor_ring; }
VkBuffer descriptor_ring_buffer() { return g_upload; }
size_t descriptor_byte_size(VkDescriptorType type) {
    const auto& p = g_descriptor_props;
    switch (type) {
        case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER: return g_features.robustBufferAccess
            ? p.robustUniformBufferDescriptorSize : p.uniformBufferDescriptorSize;
        case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER: return g_features.robustBufferAccess
            ? p.robustStorageBufferDescriptorSize : p.storageBufferDescriptorSize;
        case VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER: return p.combinedImageSamplerDescriptorSize;
        case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE: return p.storageImageDescriptorSize;
        default: return 0;
    }
}
VkPhysicalDevice vk_physical() { return g_physical; }
VkQueue vk_queue() { return g_queue; }
uint32_t vk_queue_family() { return g_family; }
bool vk_depth_clip_control() { return g_depth_clip_control; }
const VkPhysicalDeviceFeatures& vk_features() { return g_features; }

uint32_t memory_type(uint32_t bits, VkMemoryPropertyFlags want) {
    for (uint32_t k = 0; k < g_memory.memoryTypeCount; k++)
        if ((bits >> k) & 1 && (g_memory.memoryTypes[k].propertyFlags & want) == want) return k;
    return 0;
}

Upload upload_alloc(uint64_t size, uint64_t align) {
    if (async_gpu()) return frame_upload_alloc(size, align);
    uint64_t at = (g_upload_used + align - 1) & ~(align - 1);
    if (at + size > g_upload_size) {
        log("nvn/vk: upload buffer full (%llu + %llu bytes)", (unsigned long long)at, (unsigned long long)size);
        at = 0;  // wraps: this submit's earlier data may be overwritten (grow the buffer when this shows)
        replay::dedup_reset();  // shared copies may be among them
    }
    g_upload_used = at + size;
    return {g_upload, at, g_upload_ptr + at};
}

Upload upload(const void* data, uint64_t size, uint64_t align) {
    Upload u = upload_alloc(size, align);
    if (data && size) std::memcpy(u.ptr, data, size);
    return u;
}

VkDescriptorSet descriptor_set(VkDescriptorSetLayout layout) {
    if (async_gpu()) return frame_descriptor_set(layout);
    VkDescriptorSetAllocateInfo ai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
    ai.descriptorPool = g_descriptors;
    if (!ai.descriptorPool || !layout) return VK_NULL_HANDLE;
    ai.descriptorSetCount = 1;
    ai.pSetLayouts = &layout;
    VkDescriptorSet set = VK_NULL_HANDLE;
    if (p_vkAllocateDescriptorSets(g_device, &ai, &set) != VK_SUCCESS) {
        log("nvn/vk: descriptor pool exhausted");
        return VK_NULL_HANDLE;
    }
    return set;
}

VkDescriptorPool make_descriptor_pool() {
    VkDescriptorPoolSize sizes[] = {{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 65536}, {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 16384},
                                    {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 65536}, {VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 4096},
                                    {VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, 1024}, {VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER, 1024},
                                    {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 65536}};
    VkDescriptorPoolCreateInfo dpi{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
    dpi.maxSets = 32768;
    dpi.poolSizeCount = uint32_t(sizeof sizes / sizeof sizes[0]);
    dpi.pPoolSizes = sizes;
    VkDescriptorPool pool = VK_NULL_HANDLE;
    p_vkCreateDescriptorPool(g_device, &dpi, nullptr, &pool);
    return pool;
}

namespace {

void make_upload_buffer(uint64_t size) {
    VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    bi.size = size;
    bi.usage = kUploadUsage;
    if (g_descriptor_bytes)
        bi.usage |= VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT | VK_BUFFER_USAGE_RESOURCE_DESCRIPTOR_BUFFER_BIT_EXT |
                    VK_BUFFER_USAGE_SAMPLER_DESCRIPTOR_BUFFER_BIT_EXT;
    p_vkCreateBuffer(g_device, &bi, nullptr, &g_upload);
    VkMemoryRequirements req{};
    p_vkGetBufferMemoryRequirements(g_device, g_upload, &req);
    VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    VkMemoryAllocateFlagsInfo flags{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO};
    flags.flags = VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT;
    if (g_descriptor_bytes) ai.pNext = &flags;
    ai.allocationSize = req.size;
    ai.memoryTypeIndex = upload_memory_type(req.memoryTypeBits);  // nvn_caps.cpp (NX_RING_CACHED)
    p_vkAllocateMemory(g_device, &ai, nullptr, &g_upload_memory);
    p_vkBindBufferMemory(g_device, g_upload, g_upload_memory, 0);
    void* p = nullptr;
    p_vkMapMemory(g_device, g_upload_memory, 0, VK_WHOLE_SIZE, 0, &p);
    g_upload_ptr = static_cast<uint8_t*>(p);
    g_upload_size = size;
    if (g_descriptor_bytes) {
        VkBufferDeviceAddressInfo address{VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO};
        address.buffer = g_upload;
        g_descriptor_ring = p_vkGetBufferDeviceAddress(g_device, &address);
        if (g_descriptor_ring % g_descriptor_props.descriptorBufferOffsetAlignment)
            g_descriptor_ring = 0;
        log("nvn/vk: descriptor buffer %s (offset alignment %llu)",
            g_descriptor_ring ? "enabled" : "unavailable", (unsigned long long)g_descriptor_props.descriptorBufferOffsetAlignment);
    }
}

bool begin(bool replay = false) {
    if (async_gpu()) return (g_cb = frame_begin(replay)) != VK_NULL_HANDLE;
    p_vkResetCommandBuffer(g_cb, 0);
    VkCommandBufferBeginInfo bi{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
    bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    return check(p_vkBeginCommandBuffer(g_cb, &bi), "vkBeginCommandBuffer");
}

// Where the submitting thread's time goes, logged with the draw stats, per presented frame: the replay (recording
// into Vulkan), vkQueueSubmit (Metal encoding happens inside it), fences waited for, the rest of gpu_submit (object
// drain, image frees, write-backs), and gpu_present as a whole; bytes through the upload buffer.
struct Timing {
    uint64_t submits = 0, replay_ns = 0, encode_ns = 0, fence_ns = 0, submit_ns = 0, present_ns = 0, upload_bytes = 0;
} g_timing;
static catherine::profile::Counters profile_counters() {
    const auto& t=g_timing;
    return {t.replay_ns,t.encode_ns,t.fence_ns,t.present_ns,t.upload_bytes,t.submits};
}

void end_and_wait(VkSemaphore wait, VkSemaphore signal) {
    replay::written_wait_async_skin_jobs(); // synchronous submits/presents/debug submissions
    uint64_t t0 = plat::monotonic_ns();
    p_vkEndCommandBuffer(g_cb);
    VkPipelineStageFlags stage = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;
    VkSubmitInfo si{VK_STRUCTURE_TYPE_SUBMIT_INFO};
    si.commandBufferCount = 1;
    si.pCommandBuffers = &g_cb;
    if (wait) {
        si.waitSemaphoreCount = 1;
        si.pWaitSemaphores = &wait;
        si.pWaitDstStageMask = &stage;
    }
    if (signal) {
        si.signalSemaphoreCount = 1;
        si.pSignalSemaphores = &signal;
    }
    p_vkResetFences(g_device, 1, &g_fence);
    bool queued = check(p_vkQueueSubmit(g_queue, 1, &si, g_fence), "vkQueueSubmit");
    uint64_t t1 = plat::monotonic_ns();
    // 2 s at most: a frame's work takes milliseconds; longer is a shader that does not end.
    if (queued) {
        VkResult w = p_vkWaitForFences(g_device, 1, &g_fence, VK_TRUE, 2'000'000'000ull);
        if (w == VK_TIMEOUT) gpu_hung("a submit did not finish in 2 s");
        check(w, "vkWaitForFences");
    }
    frame_times().encode_ns += t1 - t0, frame_times().fence_ns += plat::monotonic_ns() - t1;
}

void log_timing(uint64_t frames) {
    auto ms = [&](uint64_t ns) { return double(ns) / 1e6 / double(frames); };
    static uint64_t last = 0;  // wall clock: the real frame rate
    uint64_t now = plat::monotonic_ns();
    double fps = last ? double(frames) * 1e9 / double(now - last) : 0.0;
    last = now;
    const Timing& t = g_timing;
    uint64_t known = t.replay_ns + t.encode_ns + t.fence_ns;
    log("nvn/vk: per frame over %llu: %.1f fps, %.1f submits, replay %.2f ms, submit (encode) %.2f ms, fence wait "
        "%.2f ms, other %.2f ms, present %.2f ms, upload %.2f MB",
        (unsigned long long)frames, fps, double(t.submits) / double(frames), ms(t.replay_ns), ms(t.encode_ns),
        ms(t.fence_ns), ms(t.submit_ns > known ? t.submit_ns - known : 0), ms(t.present_ns),
        double(t.upload_bytes) / 1e6 / double(frames));
    frame_log(frames);
    creation_log(frames);  // pipelines and ASTC decodes of the window; saves the pipeline cache now and then
    // Rebase the previous sample across the log counter reset (unsigned deltas).
    auto& previous=catherine::profile::recorder.previous;
    previous=previous-profile_counters();
    g_timing = {};
}

// gpu_present's time, whatever way it returns.
struct PresentTimer {
    uint64_t t0 = plat::monotonic_ns();
    ~PresentTimer() { g_timing.present_ns += plat::monotonic_ns() - t0; }
};

}  // namespace

uint64_t draw_take_dump_request();          // nvn_draw.cpp

namespace {
std::shared_ptr<const DeferredValues> g_deferred;  // the submit being replayed (replay thread only)
}
const DeferredValues* current_deferred() { return g_deferred.get(); }

void frame_join_write_backs();  // nvn_frames.cpp
void gpu_submit(const std::vector<std::shared_ptr<CmdList>>& lists, std::shared_ptr<const DeferredValues> deferred) {
    g_deferred = std::move(deferred);
    std::lock_guard lk(g_gpu);
    frame_join_write_backs();  // perf 2026-11-22
    uint64_t t_in = plat::monotonic_ns();
    const FrameTimes f_in = frame_times();
    uint64_t lists_epoch = 0;
    for (auto& l : lists) lists_epoch = std::max(lists_epoch, l->epoch);
    ReplayScope replay(lists_epoch);  // the texture mark (#55, #57), then drain_objects (under the GPU lock, #50)
    native_resources::Scope native_resource_scope; // released before ReplayScope and its next object drain
    native_bindings::Scope native_binding_scope; // snapshots die before resource leases and ReplayScope
    if (!init()) return;
    bool async = async_gpu();
    if (!async) {  // the previous submit was waited for: all of it is free
        free_retired_images(UINT64_MAX);
        p_vkResetDescriptorPool(g_device, g_descriptors, 0);
        g_upload_used = 0;
    } else if (pipelined()) {  // what the retired submits were the last to use (they free nothing themselves)
        free_retired_images(frame_completed());
    }
    if (!begin(true)) return;
    draw_begin_submit();
    gpu_profile_begin(g_cb);
    zero_draws_begin_submit(g_cb);
    // Pipelined: the part up to the last dispatch is queued as soon as it is recorded (nvn_frames.cpp). Not with the
    // profile or the zero-draw queries: they span the submit, which is then waited for whole.
    size_t split_after = gpu_profile_on() || zero_draws_on() ? SIZE_MAX : frame_plan_split(lists);
    uint64_t t0 = plat::monotonic_ns();
    const FrameTimes f0 = frame_times();
    Targets st;
    for (size_t k = 0; k < lists.size(); k++) {
        replay_list(g_cb, st, *lists[k], 0);
        // After the last list with a dispatch, unless nothing follows it (replay_list may have split inside a list).
        g_cb = k == split_after && k + 1 < lists.size() ? frame_split(g_cb) : frame_cb(g_cb);
    }
    draw_end_rendering(g_cb);
    const FrameTimes f1 = frame_times();  // the first part's submit and ring waits are not replay time
    g_timing.submits++;
    g_timing.replay_ns += plat::monotonic_ns() - t0 - (f1.encode_ns - f0.encode_ns) - (f1.fence_ns - f0.fence_ns);
    g_timing.upload_bytes += async ? frame_upload_used() : g_upload_used;
    gpu_profile_mark(g_cb, "end");
    if (async)  // the profile, zero-draw queries and snapshots read this submit's results right below: waited for
        frame_submit(VK_NULL_HANDLE, VK_NULL_HANDLE, draw_take_write_backs(),
                     gpu_profile_on() || zero_draws_on() || debug_snapshots_pending());
    else
        end_and_wait(VK_NULL_HANDLE, VK_NULL_HANDLE);
    draw_end_submit();  // not waited for: snapshots only (the write-backs went with the submit)
    gpu_profile_collect(), zero_draws_collect();
    debug_dump_requested(draw_take_dump_request());  // reads back in a submit of its own, which it waits for
    const FrameTimes f2 = frame_times();
    g_timing.encode_ns += f2.encode_ns - f_in.encode_ns, g_timing.fence_ns += f2.fence_ns - f_in.fence_ns;
    g_timing.submit_ns += plat::monotonic_ns() - t_in;
}

// Headless: the presented texture is only counted, logged and dumped (no swapchain). Nothing is submitted unless a
// frame dump is due: the empty submit was a Metal command buffer and a fence wait per frame.
void present_headless(uint64_t texture) {
    (void)present_pass_wanted(); // Pump in-game picker input even without a requested frame dump.
    screenshot_prepare_frame();
    GpuImage* src = image_of(texture);  // made here if new, as before (the targets rendered into it share it, #44)
    static uint64_t presents = 0;
    presents++;
    if (presents % 60 == 0) {
        PeriodicRenderLogScope periodic_log;
        if (presents % (presents < 300 ? 60 : 300) == 0) draw_log_stats();
        log_timing(60);
        gpu_profile_log(60);
        if (presents % 300 == 0) zero_draws_log();
    }
    if (!frame_dump_due(presents)) return;
    if (src && src->layout != VK_IMAGE_LAYOUT_UNDEFINED && begin()) {
        GpuImage* shown = src;  // NX_PRESENT_TEST: what the present pass would put on a display (nvn_present.cpp)
        if (GpuImage* test = present_pass_test_target(); test && present_pass_record(g_cb, *src, nullptr, 0))
            test->layout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, shown = test;
        transition(g_cb, *shown, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        bool dump = frame_dump_record(g_cb, *shown);
        if (async_gpu())
            frame_submit(VK_NULL_HANDLE, VK_NULL_HANDLE, {}, dump);  // a dumped frame is waited for
        else
            end_and_wait(VK_NULL_HANDLE, VK_NULL_HANDLE);
        if (dump) {present_post_aa_timing();frame_dump_write(*shown, presents);debug_snapshots_write();}
    }
    debug_dump_textures(presents);
}

// perf 2026-11-22: vkQueuePresentKHR (~0.2 ms in the driver) on a thread of its own. The blit's submit has
// returned before the hand-off, every real queue call holds cmdthread86's queue mutex, and the next gpu_present
// joins it before anything else (acquire, swapchain changes), then applies the original out-of-date/suboptimal
// handling to its result. CATHERINE_PRESENT_THREAD=0: present inline, as before.
namespace present_thread {
struct Worker {
    std::mutex m;
    std::condition_variable cv;
    bool job = false, busy = false, have_result = false;
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    uint32_t index = 0;
    VkSemaphore wait = VK_NULL_HANDLE;
    uint64_t presents = 0;
    VkResult result = VK_SUCCESS;
};
Worker g_worker;
void loop() {
#ifdef _WIN32
    SetThreadDescription(GetCurrentThread(), L"nvn present");
#else
    plat::set_thread_name("nvn present");
#endif
    if (const char* e = std::getenv("CATHERINE_PRESENT_THREAD_HINT"); e && e[0] == '1') plat::perf_hint_thread();
    for (;;) {
        std::unique_lock lk(g_worker.m);
        g_worker.cv.wait(lk, [] { return g_worker.job; });
        g_worker.job = false;
        VkSwapchainKHR sc = g_worker.swapchain;
        uint32_t index = g_worker.index;
        VkSemaphore wait = g_worker.wait;
        const uint64_t presents = g_worker.presents;
        lk.unlock();
        VkPresentInfoKHR pi{VK_STRUCTURE_TYPE_PRESENT_INFO_KHR};
        pi.waitSemaphoreCount = 1;
        pi.pWaitSemaphores = &wait;
        pi.swapchainCount = 1;
        pi.pSwapchains = &sc;
        pi.pImageIndices = &index;
        const VkResult r = p_vkQueuePresentKHR(g_queue, &pi);
#if defined(_WIN32)
        catherine_perf::record_present(presents, int32_t(r));
#endif
        lk.lock();
        g_worker.result = r, g_worker.have_result = true, g_worker.busy = false;
        g_worker.cv.notify_all();
    }
}
bool on() {
    static const bool setting = [] { const char* e = std::getenv("CATHERINE_PRESENT_THREAD"); return !(e && e[0] == '0'); }();
    return setting && ::cmdthread86::installed();
}
// Waits for the pending present; true and its result if there was one since the last join.
bool join(VkResult& r) {
    std::unique_lock lk(g_worker.m);
    g_worker.cv.wait(lk, [] { return !g_worker.busy; });
    if (!g_worker.have_result) return false;
    g_worker.have_result = false;
    r = g_worker.result;
    return true;
}
void start(VkSwapchainKHR sc, uint32_t index, VkSemaphore wait, uint64_t presents) {
    static std::once_flag once;
    std::call_once(once, [] { std::thread(loop).detach(); });
    VkResult ignored;
    join(ignored);
    std::lock_guard lk(g_worker.m);
    g_worker.swapchain = sc, g_worker.index = index, g_worker.wait = wait, g_worker.presents = presents;
    g_worker.job = true, g_worker.busy = true;
    g_worker.cv.notify_all();
}
}  // namespace present_thread

void gpu_present(uint64_t texture, const int32_t* crop) {
    perf22::frame();
    perf22::seq_frame();
    perf22::Scope ps_present(perf22::Present);
    plat::perf_hint_thread();  // the thread that presents takes part in the frame (perf_hint.cpp)
    std::lock_guard lk(g_gpu);
    if (present_thread::on()) {  // perf 2026-11-22: the previous frame's present, and its result
        VkResult previous = VK_SUCCESS;
        if (present_thread::join(previous) && g_swapchain) {
#ifdef _WIN32
            if(g_exclusive.lost(previous))previous=VK_SUCCESS;
#endif
            bool remake = previous == VK_ERROR_OUT_OF_DATE_KHR;
            if (previous == VK_SUBOPTIMAL_KHR) {
                VkSurfaceCapabilitiesKHR caps{};
                p_vkGetPhysicalDeviceSurfaceCapabilitiesKHR(g_physical, g_surface, &caps);
                remake = caps.currentExtent.width != g_sc_current.width || caps.currentExtent.height != g_sc_current.height ||
                         (present_pass_wanted() && !present_pass_failed() && caps.currentTransform != g_sc_transform);
            }
            if (remake) make_swapchain();
        }
    }
    PresentTimer timer;
    const int profiling=catherine::profile::state.load(std::memory_order_relaxed);
    if(profiling>=catherine::profile::Start && profiling<=catherine::profile::Stop)
        catherine::profile::recorder.sample(timer.t0,profile_counters(),profiling);
    drain_objects();  // under the GPU lock, as in gpu_submit
    if (!init()) return;
    if (!async_gpu() || pipelined()) free_retired_images(async_gpu() ? frame_completed() : UINT64_MAX);
    if (plat::headless()) {
#ifdef _WIN32
        if(catherine_window_exclusive_requested())g_exclusive.fail("a hidden/headless window cannot acquire a display");
#endif
        return present_headless(texture);
    }
    if (plat::window_minimized()) return;
    if (plat::window_generation() != g_window_gen) {  // Android: a new window after home or the lock screen
        release_swapchain();
        log("nvn/vk: new window: surface and swapchain re-made");
        if (!make_surface()) return;
    }
    if (g_swapchain && g_sc_presentation!=catherine::requested_presentation_settings())
        if(!make_swapchain())return;
    if (!g_swapchain && !make_swapchain()) return;
#ifdef _WIN32
    if(catherine_window_exclusive_requested()&&!g_exclusive.created&&
       catherine_window_exclusive_status()==CATHERINE_EXCLUSIVE_PENDING&&
       IsWindowVisible(static_cast<HWND>(g_window))&&GetForegroundWindow()==static_cast<HWND>(g_window)){
        if(!make_swapchain())return;
    }
    g_exclusive.update(g_device,g_swapchain,GetForegroundWindow()==static_cast<HWND>(g_window));
#endif
    uint32_t index = 0;
    VkSemaphore acquired = async_gpu() ? frame_acquire_semaphore() : g_acquired;
    const uint64_t ps_acq = perf22::start();
    VkResult r = p_vkAcquireNextImageKHR(g_device, g_swapchain, UINT64_MAX, acquired, VK_NULL_HANDLE, &index);
    perf22::add(perf22::PrAcquire, ps_acq);
    const uint64_t ps_rec = perf22::start();
#ifdef _WIN32
    if(g_exclusive.lost(r))return;
#endif
    if (r == VK_ERROR_OUT_OF_DATE_KHR) {
        make_swapchain();
        return;
    }
    if (!check(r, "vkAcquireNextImageKHR") || !begin()) return;
    screenshot_prepare_frame();
    GpuImage* src = image_of(texture);
    GpuImage dst;
    dst.image = g_sc_images[index];
    dst.format = g_sc_format;
    if (src) {
        if (src->layout == VK_IMAGE_LAYOUT_UNDEFINED) {  // never rendered: dark grey, to tell it from a failure
            transition(g_cb, *src, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
            VkClearColorValue v{{0.08f, 0.08f, 0.1f, 1.0f}};
            VkImageSubresourceRange rr{VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
            p_vkCmdClearColorImage(g_cb, src->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &v, 1, &rr);
        }
    }
    // FXAA can be selected live after a swapchain was created for the plain blit.
    // This is a cache hit after the first enabled frame; targets retire with the swapchain.
    if (present_pass_wanted() && !present_pass_failed())
        present_pass_targets(g_sc_format, g_sc_images, g_sc_extent, g_sc_transform);
    bool drawn = src && present_pass_record(g_cb, *src, crop, index);  // nvn_present.cpp: leaves dst PRESENT_SRC
    if (src && !drawn) transition(g_cb, *src, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    if (!drawn) transition(g_cb, dst, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    if (src && !drawn) {
        VkImageBlit blit{};
        blit.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        blit.srcOffsets[1] = {int32_t(src->width), int32_t(src->height), 1};
        if (crop && crop[2] > 0 && crop[3] > 0 && crop[0] + crop[2] <= int32_t(src->width) &&
            crop[1] + crop[3] <= int32_t(src->height))  // nvnWindowSetCrop
            blit.srcOffsets[0] = {crop[0], crop[1], 0}, blit.srcOffsets[1] = {crop[0] + crop[2], crop[1] + crop[3], 1};
        blit.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        const auto picture=catherine::ultrawide::fit_picture(g_sc_extent.width,g_sc_extent.height,
            unsigned(blit.srcOffsets[1].x-blit.srcOffsets[0].x),
            unsigned(blit.srcOffsets[1].y-blit.srcOffsets[0].y));
        if(picture.width!=g_sc_extent.width || picture.height!=g_sc_extent.height) {
            VkClearColorValue black{{0,0,0,1}};
            VkImageSubresourceRange range{VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,1};
            p_vkCmdClearColorImage(g_cb,dst.image,VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,&black,1,&range);
            // The clear and blit both write the swapchain image.
            VkImageMemoryBarrier barrier{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
            barrier.srcAccessMask=barrier.dstAccessMask=VK_ACCESS_TRANSFER_WRITE_BIT;
            barrier.oldLayout=barrier.newLayout=VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
            barrier.srcQueueFamilyIndex=barrier.dstQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED;
            barrier.image=dst.image;barrier.subresourceRange=range;
            p_vkCmdPipelineBarrier(g_cb,VK_PIPELINE_STAGE_TRANSFER_BIT,VK_PIPELINE_STAGE_TRANSFER_BIT,
                0,0,nullptr,0,nullptr,1,&barrier);
        }
        blit.dstOffsets[0]={int32_t(picture.x),int32_t(picture.y),0};
        blit.dstOffsets[1]={int32_t(picture.x+picture.width),int32_t(picture.y+picture.height),1};
        p_vkCmdBlitImage(g_cb, src->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, dst.image,
                         VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blit, VK_FILTER_LINEAR);
    }
    if (!drawn) transition(g_cb, dst, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
    static uint64_t presents = 0;
    presents++;
    if (presents % 60 == 0) {
        PeriodicRenderLogScope periodic_log;
        if (presents % (presents < 300 ? 60 : 300) == 0) draw_log_stats();
        log_timing(60);
        gpu_profile_log(60);
        if (presents % 300 == 0) zero_draws_log();
    }
    frame_sig_flush(presents);
    const bool due = frame_dump_due(presents);
    const bool photo=src&&screenshot_capture_due(*src);
    GpuImage* readback=photo?present_pass_clean_source(src):src;
    bool dump=readback&&(due||photo);
    if(dump)transition(g_cb,*readback,VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    dump=dump&&frame_dump_record(g_cb,*readback);
    VkSemaphore rendered = g_present_ready[index];
    perf22::add(perf22::PrRecord, ps_rec);
    const uint64_t ps_sub = perf22::start();
    if (async_gpu())  // the blit's fence is not waited for (vkQueuePresentKHR waits on `rendered`); a dumped frame is
        frame_submit(acquired, rendered, {}, dump);
    else
        end_and_wait(acquired, rendered);
    if(dump&&due)frame_dump_write(*readback,presents);
    if(photo){if(dump)screenshot_write(*readback);else screenshot_capture_failed();}
    if (due) debug_dump_textures(presents);
    VkPresentInfoKHR pi{VK_STRUCTURE_TYPE_PRESENT_INFO_KHR};
    pi.waitSemaphoreCount = 1;
    pi.pWaitSemaphores = &rendered;
    pi.swapchainCount = 1;
    pi.pSwapchains = &g_swapchain;
    pi.pImageIndices = &index;
    perf22::add(perf22::PrSubmit, ps_sub);
    const uint64_t ps_q = perf22::start();
    if (present_thread::on()) {
        present_thread::start(g_swapchain, index, rendered, presents);
        perf22::add(perf22::PrQueue, ps_q);
        plat::frame_presented();
        return;
    }
    r = p_vkQueuePresentKHR(g_queue, &pi);
    perf22::add(perf22::PrQueue, ps_q);
#if defined(_WIN32)
    catherine_perf::record_present(presents, int32_t(r));
#endif
    plat::frame_presented();  // cores, CPU time, present intervals (frame_stats.cpp)
    // SUBOPTIMAL re-makes the swapchain only when the surface size changed: Android returns it for every present when
    // the swapchain's transform is not the display's (a Galaxy S23 did for Hades), a rebuild per frame.
    bool remake = r == VK_ERROR_OUT_OF_DATE_KHR;
#ifdef _WIN32
    if(g_exclusive.lost(r))return;
#endif
    if (r == VK_SUBOPTIMAL_KHR) {  // compared with what the swapchain was made from (its extent may be turned)
        VkSurfaceCapabilitiesKHR caps{};
        p_vkGetPhysicalDeviceSurfaceCapabilitiesKHR(g_physical, g_surface, &caps);
        remake = caps.currentExtent.width != g_sc_current.width || caps.currentExtent.height != g_sc_current.height ||
                 (present_pass_wanted() && !present_pass_failed() && caps.currentTransform != g_sc_transform);
    }
    if (remake) make_swapchain();
}

// Includes pipelined submits: gpu_serial() intentionally returns0 for that mode.
extern "C" int catherine_resolution_gpu_retire(void) {
    std::lock_guard lock(g_gpu);
    if (!g_device) return 0;
    if (async_gpu()) frame_wait_all();
    // Also complete presentation work before replacing the guest NVN window.
    return p_vkDeviceWaitIdle(g_device) == VK_SUCCESS;
}

}  // namespace nx::nvn
