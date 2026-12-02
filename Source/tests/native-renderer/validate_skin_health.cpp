#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <vulkan/vulkan.h>
#include "native_skin_pipeline.h"
#include "native_skin_health.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>

// Use the production monitor and real GPU, including controlled wrong output.
static unsigned reports=0;
static void report(const char* reason,bool unusable) {
    ++reports;std::printf("Expected fallback: %s\n",reason);assert(!unusable);
}
static void check(VkResult r) {assert(r==VK_SUCCESS);}
int main(int argc,char** argv) {
    std::fesetround(FE_DOWNWARD);unsigned control=_mm_getcsr();
    {skin_reference::Rounding rounding;assert(std::fegetround()==FE_TONEAREST);}
    assert(std::fegetround()==FE_DOWNWARD&&_mm_getcsr()==control);std::fesetround(FE_TONEAREST);
    assert(argc==2);auto directory=std::filesystem::path(argv[1]);std::filesystem::create_directories(directory);
    auto cache=directory/"catherine-skinning.cache";
    assert(skin_health::write_failure(cache,"one","known mismatch"));std::string reason;
    assert(skin_health::read_failure(cache,"one",reason)&&reason=="known mismatch");
    assert(!skin_health::read_failure(cache,"different driver",reason));
    {std::ofstream file(cache);file<<"one\n";}
    assert(!skin_health::read_failure(cache,"one",reason));std::filesystem::remove(cache);
    _putenv_s("RECOMPLAUNCHER_DATA",directory.string().c_str());
    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};app.apiVersion=VK_API_VERSION_1_2;
    VkInstanceCreateInfo ii{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};ii.pApplicationInfo=&app;VkInstance instance{};check(vkCreateInstance(&ii,nullptr,&instance));
    uint32_t count=0;check(vkEnumeratePhysicalDevices(instance,&count,nullptr));assert(count);std::vector<VkPhysicalDevice> devices(count);check(vkEnumeratePhysicalDevices(instance,&count,devices.data()));
    auto physical=devices[0];VkPhysicalDeviceProperties props{};vkGetPhysicalDeviceProperties(physical,&props);
    std::printf("Skinning health check on %s\n",props.deviceName);
    uint32_t families=0;vkGetPhysicalDeviceQueueFamilyProperties(physical,&families,nullptr);std::vector<VkQueueFamilyProperties> queues(families);vkGetPhysicalDeviceQueueFamilyProperties(physical,&families,queues.data());
    uint32_t family=0;while(family<families&&!(queues[family].queueFlags&VK_QUEUE_COMPUTE_BIT))++family;assert(family<families);
    float priority=1;VkDeviceQueueCreateInfo qi{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};qi.queueFamilyIndex=family;qi.queueCount=1;qi.pQueuePriorities=&priority;
    VkPhysicalDeviceBufferDeviceAddressFeatures bda{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES};bda.bufferDeviceAddress=VK_TRUE;
    VkPhysicalDeviceFeatures features{};features.shaderInt64=VK_TRUE;VkDeviceCreateInfo di{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};di.pNext=&bda;di.pEnabledFeatures=&features;di.queueCreateInfoCount=1;di.pQueueCreateInfos=&qi;
    VkDevice device{};check(vkCreateDevice(physical,&di,nullptr,&device));VkQueue queue{};vkGetDeviceQueue(device,family,0,&queue);
    auto initialize=[&](skin_health::Monitor& monitor,const char* build="test build") {monitor.initialize(physical,device,queue,family,true,true,build,report);};
    skin_health::Monitor healthy;initialize(healthy);assert(healthy.ready&&!healthy.failed&&healthy.startup_checks==12&&reports==0);assert(!std::filesystem::exists(cache));
    assert(skin_health::identity(physical,"changed build")!=healthy.key);
    // Deliberate startup mismatch must latch once and persist the actual reason.
    _putenv_s("CATHERINE_TEST_SKIN_FAILURE","startup");skin_health::Monitor broken;initialize(broken);
    assert(broken.failed&&!broken.ready&&reports==1);assert(broken.reason.find("CPU ")!=std::string::npos);
    assert(skin_health::read_failure(cache,broken.key,reason)&&reason==broken.reason);
    assert(!broken.fail("second error")&&reports==1);
    _putenv_s("CATHERINE_TEST_SKIN_FAILURE","");skin_health::Monitor remembered;initialize(remembered);
    assert(remembered.failed&&remembered.startup_checks==0&&!remembered.pipeline.layout&&reports==2);
    assert(remembered.reason.find("previous GPU/driver test failed")!=std::string::npos);
    // A new renderer build ignores the old failure and performs a fresh test.
    skin_health::Monitor updated;initialize(updated,"updated build");assert(updated.ready&&!updated.failed&&updated.startup_checks==12);
    // Mismatch in the first real-input preflight also falls back before recording.
    std::filesystem::remove(cache);_putenv_s("CATHERINE_TEST_SKIN_FAILURE","live");
    uint32_t source[16]{},palette[16]{},prior[8]{};source[3]=source[8]=palette[0]=palette[5]=palette[10]=0x3f800000u;
    assert(!healthy.check_live((uint8_t*)source,(uint8_t*)palette,(uint8_t*)prior,1,1,false,false));
    assert(healthy.failed&&reports==3&&healthy.live_checks==0&&healthy.reason.find("initial character")!=std::string::npos);
    assert(!healthy.check_live((uint8_t*)source,(uint8_t*)palette,(uint8_t*)prior,1,1,false,false)&&reports==3);
    std::filesystem::remove(cache);_putenv_s("CATHERINE_TEST_SKIN_FAILURE","");
    // Missing native-GPU capabilities take CPU fallback without a submission.
    skin_health::Monitor missing;missing.initialize(physical,device,queue,family,false,true,"test build",report);
    assert(missing.failed&&!missing.pipeline.layout&&missing.startup_checks==0&&reports==4);
    assert(missing.reason.find("shaderInt64")!=std::string::npos);
    check(vkDeviceWaitIdle(device));for(auto* m:{&healthy,&broken,&updated})m->pipeline.destroy(device);
    vkDestroyDevice(device,nullptr);vkDestroyInstance(instance,nullptr);std::filesystem::remove(cache);
    std::puts("PASS: real shaders, baseline CPU reference, forced startup/live failure, cache invalidation and missing feature fallback");
}
