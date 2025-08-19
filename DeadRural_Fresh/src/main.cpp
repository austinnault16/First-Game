#include <cstdio>
#include <cstdint>
#include <vector>
#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

int main() {
  if (!glfwInit()) {
    std::fprintf(stderr, "Failed to initialize GLFW\n");
    return -1;
  }

  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  GLFWwindow* window = glfwCreateWindow(1280, 720, "DeadRural - Minimal Window", nullptr, nullptr);
  if (!window) {
    std::fprintf(stderr, "Failed to create window\n");
    glfwTerminate();
    return -1;
  }

  VkApplicationInfo appInfo{};
  appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  appInfo.pApplicationName = "DeadRural";
  appInfo.applicationVersion = VK_MAKE_VERSION(0, 1, 0);
  appInfo.pEngineName = "DeadRural";
  appInfo.engineVersion = VK_MAKE_VERSION(0, 1, 0);
  appInfo.apiVersion = VK_API_VERSION_1_2;

  VkInstanceCreateInfo ici{};
  ici.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  ici.pApplicationInfo = &appInfo;

  VkInstance instance = VK_NULL_HANDLE;
  VkResult r = vkCreateInstance(&ici, nullptr, &instance);
  if (r != VK_SUCCESS) {
    std::fprintf(stderr, "vkCreateInstance failed (%d)\n", (int)r);
    glfwDestroyWindow(window);
    glfwTerminate();
    return -1;
  }

  uint32_t gpuCount = 0;
  vkEnumeratePhysicalDevices(instance, &gpuCount, nullptr);
  std::vector<VkPhysicalDevice> gpus((size_t)gpuCount);
  if (gpuCount > 0) {
    vkEnumeratePhysicalDevices(instance, &gpuCount, gpus.data());
  }

  std::printf("Vulkan: Found %u device(s)\n", (unsigned)gpuCount);
  for (uint32_t i = 0; i < gpuCount; ++i) {
    VkPhysicalDeviceProperties props{};
    vkGetPhysicalDeviceProperties(gpus[i], &props);
    std::printf("GPU %u: %s (API %u.%u.%u)\n",
      i,
      props.deviceName,
      VK_VERSION_MAJOR(props.apiVersion),
      VK_VERSION_MINOR(props.apiVersion),
      VK_VERSION_PATCH(props.apiVersion));
  }

  while (!glfwWindowShouldClose(window)) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
      glfwSetWindowShouldClose(window, 1);
    }
    glfwPollEvents();
  }

  vkDestroyInstance(instance, nullptr);
  glfwDestroyWindow(window);
  glfwTerminate();
  return 0;
}
