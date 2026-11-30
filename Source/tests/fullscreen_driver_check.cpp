// Query the actual driver and create an exclusive-capable swapchain on a hidden
// window. Never show the window or acquire display ownership during this check.
#define WIN32_LEAN_AND_MEAN
#define VK_USE_PLATFORM_WIN32_KHR
#include <windows.h>
#include <vulkan/vulkan.h>
#include <cstdio>
#include <cstring>
#include <vector>
#include <cassert>

int main() {
    WNDCLASSW wc{};wc.lpfnWndProc=DefWindowProcW;wc.hInstance=GetModuleHandleW(nullptr);wc.lpszClassName=L"CatherineHiddenExclusiveCheck";
    assert(RegisterClassW(&wc));
    HWND window=CreateWindowExW(WS_EX_TOOLWINDOW,wc.lpszClassName,L"Hidden driver check",WS_POPUP,0,0,1920,1080,nullptr,nullptr,wc.hInstance,nullptr);
    assert(window&&!IsWindowVisible(window));
    const char *extensions[]={VK_KHR_SURFACE_EXTENSION_NAME,VK_KHR_WIN32_SURFACE_EXTENSION_NAME,VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME};
    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};app.apiVersion=VK_API_VERSION_1_1;
    VkInstanceCreateInfo ici{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};ici.pApplicationInfo=&app;ici.enabledExtensionCount=3;ici.ppEnabledExtensionNames=extensions;
    VkInstance instance{};assert(vkCreateInstance(&ici,nullptr,&instance)==VK_SUCCESS);
    VkWin32SurfaceCreateInfoKHR sci{VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR};sci.hinstance=wc.hInstance;sci.hwnd=window;
    VkSurfaceKHR surface{};assert(vkCreateWin32SurfaceKHR(instance,&sci,nullptr,&surface)==VK_SUCCESS);
    uint32_t count=0;assert(vkEnumeratePhysicalDevices(instance,&count,nullptr)==VK_SUCCESS&&count);
    std::vector<VkPhysicalDevice> devices(count);vkEnumeratePhysicalDevices(instance,&count,devices.data());
    bool checked=false;
    for(auto physical:devices) {
        VkPhysicalDeviceProperties props{};vkGetPhysicalDeviceProperties(physical,&props);
        uint32_t n=0;vkEnumerateDeviceExtensionProperties(physical,nullptr,&n,nullptr);std::vector<VkExtensionProperties> available(n);vkEnumerateDeviceExtensionProperties(physical,nullptr,&n,available.data());
        bool exclusive=false;for(auto& e:available)exclusive|=!std::strcmp(e.extensionName,VK_EXT_FULL_SCREEN_EXCLUSIVE_EXTENSION_NAME);
        std::printf("GPU: %s; exclusive extension: %s\n",props.deviceName,exclusive?"yes":"no");
        if(!exclusive)continue;
        vkGetPhysicalDeviceQueueFamilyProperties(physical,&n,nullptr);std::vector<VkQueueFamilyProperties> queues(n);vkGetPhysicalDeviceQueueFamilyProperties(physical,&n,queues.data());
        uint32_t family=n;for(uint32_t i=0;i<n;++i){VkBool32 present=0;vkGetPhysicalDeviceSurfaceSupportKHR(physical,i,surface,&present);if(present&&(queues[i].queueFlags&VK_QUEUE_GRAPHICS_BIT)){family=i;break;}}
        if(family==n)continue;
        float priority=1;VkDeviceQueueCreateInfo q{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};q.queueFamilyIndex=family;q.queueCount=1;q.pQueuePriorities=&priority;
        const char *device_extensions[]={VK_KHR_SWAPCHAIN_EXTENSION_NAME,VK_EXT_FULL_SCREEN_EXCLUSIVE_EXTENSION_NAME};
        VkDeviceCreateInfo dci{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};dci.queueCreateInfoCount=1;dci.pQueueCreateInfos=&q;dci.enabledExtensionCount=2;dci.ppEnabledExtensionNames=device_extensions;
        VkDevice device{};assert(vkCreateDevice(physical,&dci,nullptr,&device)==VK_SUCCESS);
        VkSurfaceFullScreenExclusiveWin32InfoEXT monitor{VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_WIN32_INFO_EXT};monitor.hmonitor=MonitorFromWindow(window,MONITOR_DEFAULTTONEAREST);
        VkSurfaceFullScreenExclusiveInfoEXT policy{VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_INFO_EXT};policy.pNext=&monitor;policy.fullScreenExclusive=VK_FULL_SCREEN_EXCLUSIVE_APPLICATION_CONTROLLED_EXT;
        VkPhysicalDeviceSurfaceInfo2KHR info{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SURFACE_INFO_2_KHR};info.surface=surface;info.pNext=&policy;
        VkSurfaceCapabilitiesFullScreenExclusiveEXT support{VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_FULL_SCREEN_EXCLUSIVE_EXT};VkSurfaceCapabilities2KHR caps{VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_2_KHR};caps.pNext=&support;
        assert(vkGetPhysicalDeviceSurfaceCapabilities2KHR(physical,&info,&caps)==VK_SUCCESS);
        std::printf("Monitor exclusive support: %s\n",support.fullScreenExclusiveSupported?"yes":"no");
        if(support.fullScreenExclusiveSupported) {
            auto modes=reinterpret_cast<PFN_vkGetPhysicalDeviceSurfacePresentModes2EXT>(vkGetInstanceProcAddr(instance,"vkGetPhysicalDeviceSurfacePresentModes2EXT"));assert(modes);
            assert(modes(physical,&info,&n,nullptr)==VK_SUCCESS&&n);std::vector<VkPresentModeKHR> present(n);assert(modes(physical,&info,&n,present.data())==VK_SUCCESS);
            vkGetPhysicalDeviceSurfaceFormatsKHR(physical,surface,&n,nullptr);std::vector<VkSurfaceFormatKHR> formats(n);vkGetPhysicalDeviceSurfaceFormatsKHR(physical,surface,&n,formats.data());assert(n);
            VkSwapchainCreateInfoKHR ci{VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR};ci.pNext=&policy;ci.surface=surface;ci.minImageCount=caps.surfaceCapabilities.minImageCount;ci.imageFormat=formats[0].format;ci.imageColorSpace=formats[0].colorSpace;ci.imageExtent=caps.surfaceCapabilities.currentExtent;ci.imageArrayLayers=1;ci.imageUsage=VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;ci.imageSharingMode=VK_SHARING_MODE_EXCLUSIVE;ci.preTransform=caps.surfaceCapabilities.currentTransform;ci.compositeAlpha=VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;ci.presentMode=present[0];ci.clipped=VK_TRUE;
            VkSwapchainKHR swapchain{};VkResult result=vkCreateSwapchainKHR(device,&ci,nullptr,&swapchain);std::printf("Hidden exclusive-capable swapchain: %d\n",int(result));assert(result==VK_SUCCESS);vkDestroySwapchainKHR(device,swapchain,nullptr);
        }
        vkDestroyDevice(device,nullptr);checked=true;
    }
    assert(!IsWindowVisible(window));vkDestroySurfaceKHR(instance,surface,nullptr);vkDestroyInstance(instance,nullptr);DestroyWindow(window);
    std::printf("PASS driver check; display ownership was never acquired (%s).\n",checked?"capability checked":"extension unavailable");
}
