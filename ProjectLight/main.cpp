#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <iostream>
#include <memory>
#include <ft2build.h>
#include FT_FREETYPE_H  
#include "./src/App.h"

struct AllocationMetrics {
    uint32_t totalAllocated;
    uint32_t totalFreed;

    void CurrentUsage() { std::cout << "[METRICS] Current usage " << totalAllocated - totalFreed << " bytes\n"; }
};

static AllocationMetrics Metrics;

void* operator new(size_t size) {
    // std::cout << "[METRICS] Allocating " << size << " bytes\n";
    Metrics.totalAllocated += size;
    return malloc(size);
}

void operator delete(void* memory, size_t size) {
    // std::cout << "[METRICS] Freeing " << size << " bytes\n";
    Metrics.totalFreed += size;
    free(memory);
}

int main() {
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	Metrics.CurrentUsage();
	static App app;
	Metrics.CurrentUsage();
	app.Run();
	Metrics.CurrentUsage();

	return 0;
}