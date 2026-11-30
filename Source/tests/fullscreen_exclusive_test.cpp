#define WIN32_LEAN_AND_MEAN
#define VK_NO_PROTOTYPES
#define VK_USE_PLATFORM_WIN32_KHR
#include <windows.h>
#include <vulkan/vulkan.h>
#include <cassert>
#include <cstdio>
#include "../native-renderer/fullscreen_exclusive.h"
#include "../imports/base/guest-timing/include/catherine_settings_win.h"

static int wanted,status,errors,acquires,releases;
static bool supported=true;
static VkResult acquisition=VK_SUCCESS;
extern "C" int catherine_window_exclusive_requested(){return wanted;}
extern "C" int catherine_window_exclusive_status(){return status;}
extern "C" void catherine_window_exclusive_result(int value){status=value;}
extern "C" void catherine_error_report(const char*,const char*,const char*,...){++errors;}
static VkResult VKAPI_CALL capabilities(VkPhysicalDevice,const VkPhysicalDeviceSurfaceInfo2KHR *info,VkSurfaceCapabilities2KHR *out){
    auto *policy=static_cast<const VkSurfaceFullScreenExclusiveInfoEXT*>(info->pNext);assert(policy);
    assert(policy->fullScreenExclusive==VK_FULL_SCREEN_EXCLUSIVE_APPLICATION_CONTROLLED_EXT||policy->fullScreenExclusive==VK_FULL_SCREEN_EXCLUSIVE_DISALLOWED_EXT);
    if(out->pNext)static_cast<VkSurfaceCapabilitiesFullScreenExclusiveEXT*>(out->pNext)->fullScreenExclusiveSupported=supported;
    out->surfaceCapabilities.minImageCount=2;return VK_SUCCESS;
}
static VkResult VKAPI_CALL modes(VkPhysicalDevice,const VkPhysicalDeviceSurfaceInfo2KHR*,uint32_t *count,VkPresentModeKHR *out){if(out)out[0]=VK_PRESENT_MODE_FIFO_KHR;*count=1;return VK_SUCCESS;}
static VkResult VKAPI_CALL acquire(VkDevice,VkSwapchainKHR){++acquires;return acquisition;}
static VkResult VKAPI_CALL release(VkDevice,VkSwapchainKHR){++releases;return VK_SUCCESS;}
int main(){
    using nx::nvn::exclusive_screen::State;State s;VkSurfaceCapabilitiesKHR caps{};
    catherine::HostSettings settings;assert(catherine::display_mode(settings)==1&&!settings.exclusive_fullscreen);
    for(unsigned mode=0;mode<3;++mode)for(int height:{0,720,1080,1440,2160}){
        catherine::set_display_mode(settings,mode);settings.window_height=height;
        catherine::HostSettings decoded;catherine::apply_display_draft(decoded,catherine::display_draft(settings));
        assert(catherine::display_mode(decoded)==mode&&decoded.window_height==height);
    }
    wanted=0;s.prepare(VK_NULL_HANDLE,VK_NULL_HANDLE,nullptr,caps);assert(!errors&&!s.created);
    wanted=1;s.prepare(VK_NULL_HANDLE,VK_NULL_HANDLE,nullptr,caps);assert(errors==1&&status==CATHERINE_EXCLUSIVE_FAILED);
    s.enabled=true;s.capabilities=capabilities;s.present_modes=modes;s.acquire=acquire;s.release=release;
    status=CATHERINE_EXCLUSIVE_PENDING;s.prepare(VK_NULL_HANDLE,VK_NULL_HANDLE,nullptr,caps);assert(s.created&&caps.minImageCount==2);
    VkSwapchainCreateInfoKHR ci{VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR};s.configure(ci);
    assert(static_cast<const VkSurfaceFullScreenExclusiveInfoEXT*>(ci.pNext)->fullScreenExclusive==VK_FULL_SCREEN_EXCLUSIVE_APPLICATION_CONTROLLED_EXT);
    const auto device=reinterpret_cast<VkDevice>(uintptr_t(1));const auto swapchain=reinterpret_cast<VkSwapchainKHR>(uintptr_t(2));
    s.update(device,swapchain,false);assert(!acquires&&status==CATHERINE_EXCLUSIVE_PENDING);
    s.update(device,swapchain,true);assert(acquires==1&&s.acquired&&status==CATHERINE_EXCLUSIVE_ACQUIRED);
    s.update(device,swapchain,true);assert(acquires==1);
    assert(s.lost(VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT)&&!s.acquired&&status==CATHERINE_EXCLUSIVE_PENDING);
    s.update(device,swapchain,true);assert(acquires==2&&s.acquired);
    s.update(device,swapchain,false);assert(releases==1&&!s.acquired&&status==CATHERINE_EXCLUSIVE_PENDING);
    acquisition=VK_ERROR_INITIALIZATION_FAILED;s.update(device,swapchain,true);assert(status==CATHERINE_EXCLUSIVE_FAILED&&errors==2);
    s.update(device,swapchain,true);assert(acquires==3); // no repeated failing driver calls
    supported=false;status=CATHERINE_EXCLUSIVE_PENDING;s.prepare(VK_NULL_HANDLE,VK_NULL_HANDLE,nullptr,caps);assert(!s.created&&status==CATHERINE_EXCLUSIVE_FAILED);
    wanted=0;s.prepare(VK_NULL_HANDLE,VK_NULL_HANDLE,nullptr,caps);s.configure(ci);
    assert(!s.created&&static_cast<const VkSurfaceFullScreenExclusiveInfoEXT*>(ci.pNext)->fullScreenExclusive==VK_FULL_SCREEN_EXCLUSIVE_DISALLOWED_EXT);
    puts("PASS borderless defaults, 15 draft roundtrips, ownership acquire/release, focus loss, reacquisition and failure fallback");
}
