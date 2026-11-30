#pragma once
#ifdef _WIN32
#include <windows.h>
#include "C:/catherine/recomp/Source/platform/fullscreen_mode.h"
#include "C:/catherine/recomp/Source/platform/error_log.h"

namespace nx::nvn::exclusive_screen {
// Owned by the existing renderer/GPU lock. The window thread publishes intent
// atomically; it never blocks waiting for a Vulkan call while processing input.
struct State {
    bool enabled=false,created=false,acquired=false;
    PFN_vkGetPhysicalDeviceSurfaceCapabilities2KHR capabilities=nullptr;
    PFN_vkGetPhysicalDeviceSurfacePresentModes2EXT present_modes=nullptr;
    PFN_vkAcquireFullScreenExclusiveModeEXT acquire=nullptr;
    PFN_vkReleaseFullScreenExclusiveModeEXT release=nullptr;
    VkSurfaceFullScreenExclusiveWin32InfoEXT monitor{VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_WIN32_INFO_EXT};
    VkSurfaceFullScreenExclusiveInfoEXT policy{VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_INFO_EXT};

    void fail(const char *operation,VkResult result=VK_ERROR_FEATURE_NOT_PRESENT){
        if(catherine_window_exclusive_requested()){
            catherine_window_exclusive_result(CATHERINE_EXCLUSIVE_FAILED);
            CATHERINE_ERROR("Display","Exclusive fullscreen unavailable: %s (VkResult %d). Returning to the previous display mode.",operation,int(result));
        }
    }
    void prepare(VkPhysicalDevice physical,VkSurfaceKHR surface,HWND window,VkSurfaceCapabilitiesKHR& caps,bool allow_exclusive=true){
        created=false;acquired=false;
        const bool wanted=allow_exclusive&&catherine_window_exclusive_requested()!=0;
        if(!enabled||!capabilities||!present_modes||!acquire||!release){if(wanted)fail("driver does not provide fullscreen ownership");return;}
        monitor.hmonitor=MonitorFromWindow(window,MONITOR_DEFAULTTONEAREST);
        policy.pNext=&monitor;
        policy.fullScreenExclusive=wanted?VK_FULL_SCREEN_EXCLUSIVE_APPLICATION_CONTROLLED_EXT:VK_FULL_SCREEN_EXCLUSIVE_DISALLOWED_EXT;
        VkPhysicalDeviceSurfaceInfo2KHR info{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SURFACE_INFO_2_KHR};
        info.surface=surface;info.pNext=&policy;
        VkSurfaceCapabilitiesFullScreenExclusiveEXT exclusive{VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_FULL_SCREEN_EXCLUSIVE_EXT};
        VkSurfaceCapabilities2KHR result{VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_2_KHR};result.pNext=wanted?&exclusive:nullptr;
        const VkResult queried=capabilities(physical,&info,&result);
        if(queried==VK_SUCCESS&&(!wanted||exclusive.fullScreenExclusiveSupported)){
            caps=result.surfaceCapabilities;created=wanted;return;
        }
        if(wanted)fail("the selected monitor/surface cannot use exclusive mode",queried==VK_SUCCESS?VK_ERROR_FEATURE_NOT_PRESENT:queried);
        policy.fullScreenExclusive=VK_FULL_SCREEN_EXCLUSIVE_DISALLOWED_EXT;
        result.pNext=nullptr;
        if(capabilities(physical,&info,&result)==VK_SUCCESS)caps=result.surfaceCapabilities;
    }
    void configure(VkSwapchainCreateInfoKHR& info){if(enabled&&capabilities&&present_modes&&acquire&&release)info.pNext=&policy;}
    bool modes(VkPhysicalDevice physical,VkSurfaceKHR surface,uint32_t *count,VkPresentModeKHR *out){
        if(!enabled||!created||!present_modes)return false;
        VkPhysicalDeviceSurfaceInfo2KHR info{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SURFACE_INFO_2_KHR};info.surface=surface;info.pNext=&policy;
        return present_modes(physical,&info,count,out)==VK_SUCCESS;
    }
    void relinquish(VkDevice device,VkSwapchainKHR swapchain){
        if(acquired&&release&&swapchain)release(device,swapchain);
        acquired=false;
    }
    bool lost(VkResult result){
        if(result!=VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT)return false;
        acquired=false;
        if(catherine_window_exclusive_requested())catherine_window_exclusive_result(CATHERINE_EXCLUSIVE_PENDING);
        return true;
    }
    void update(VkDevice device,VkSwapchainKHR swapchain,bool foreground){
        if(!created||!swapchain||catherine_window_exclusive_status()==CATHERINE_EXCLUSIVE_FAILED)return;
        if(!catherine_window_exclusive_requested()||!foreground){
            relinquish(device,swapchain);
            if(catherine_window_exclusive_requested())catherine_window_exclusive_result(CATHERINE_EXCLUSIVE_PENDING);
            return;
        }
        if(acquired)return;
        const VkResult result=acquire(device,swapchain);
        if(result==VK_SUCCESS){acquired=true;catherine_window_exclusive_result(CATHERINE_EXCLUSIVE_ACQUIRED);}
        else fail("vkAcquireFullScreenExclusiveModeEXT",result);
    }
};
}
#endif
