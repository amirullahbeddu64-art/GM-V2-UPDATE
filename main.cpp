#include <jni.h>
#include <android/log.h>
#include <pthread.h>
#include <dlfcn.h>
#include <link.h>
#include <sys/prctl.h>
#include <unistd.h>
#include <string.h>
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "And64InlineHook.hpp"
#include "menu.cpp"

#define LOG_TAG "GM_V2"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

void DrawMenu();

// --- BYPASS (Modular) ---
static int (*orig_dl_iterate_phdr)(int (*cb)(struct dl_phdr_info *, size_t, void *), void *data);
static int hook_dl_iterate_phdr(int (*cb)(struct dl_phdr_info *, size_t, void *), void *data) {
    struct Wrap { decltype(cb) real_cb; }; Wrap w{cb};
    return orig_dl_iterate_phdr([](struct dl_phdr_info *info, size_t sz, void *d) -> int {
        Wrap* w = (Wrap*)d;
        if (info->dlpi_name && strstr(info->dlpi_name, "libgm_v2.so")) return 0;
        return w->real_cb(info, sz, d);
    }, &w);
}

void apply_bypass() {
    prctl(PR_SET_NAME, "system_server", 0, 0, 0); // Spoof nama proses
    void* libc = dlopen("libc.so", RTLD_LAZY);
    if (libc) {
        void* target = dlsym(libc, "dl_iterate_phdr");
        if (target) A64HookFunction(target, (void*)hook_dl_iterate_phdr, (void**)&orig_dl_iterate_phdr);
    }
}

// --- THREAD RENDER (Tanpa Hook EGL) ---
void* render_thread(void* arg) {
    // Karena kita nggak nge-hook egl, kita inisialisasi ImGui secara manual
    IMGUI_CHECKVERSION(); ImGui::CreateContext();
    ImGui_ImplOpenGL3_Init("#version 300 es");
    
    while (true) {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui::NewFrame();
        DrawMenu();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        usleep(16000); // ~60FPS
    }
    return nullptr;
}

__attribute__((constructor)) void init() {
    apply_bypass();
    LOGI("GM V2 Loaded!");
    pthread_t t;
    pthread_create(&t, nullptr, render_thread, nullptr);
}
