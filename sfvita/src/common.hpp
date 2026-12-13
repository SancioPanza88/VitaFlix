#pragma once
#include "providers.hpp"
using namespace SC;
#ifdef __vita__
#include <SDL2/SDL.h>
#include <psp2/gxm.h>
#include <psp2/ctrl.h>
#include <psp2/power.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/videodec.h>
#include <psp2/audioout.h>
#include <psp2/net/net.h>
#include <psp2/net/netctl.h>
#include <psp2/io/stat.h>
#include <psp2/sysmodule.h>
#include <malloc.h>
struct Mutex {
    SDL_mutex *m = nullptr;
    void init() { m = SDL_CreateMutex(); }
    void lock() { SDL_LockMutex(m); }
    void unlock() { SDL_UnlockMutex(m); }
    void destroy() { SDL_DestroyMutex(m); }
};
using Thread = SDL_Thread *;
Thread launch(int (*fn)(void *), void *p, const char *name, int mb = 1) {
    return SDL_CreateThreadWithStackSize(fn, name, mb * 1024 * 1024, p);
}
void join(Thread t) {
    if (t)
        SDL_WaitThread(t, nullptr);
}
void sleepMS(int n) {
    SDL_Delay(n);
}
const string assets = "app0:data/", save = "ux0:data/streamflix/";
void logmsg(string s) {
    if (FILE *f = fopen((save + "vita.log").c_str(), "a")) {
        fprintf(f, "%s\n", s.c_str());
        fclose(f);
    }
}
#else
#include <thread>
#include <mutex>
struct Mutex : std::mutex {
    void init() {}
    void destroy() {}
};
using Thread = std::thread *;
Thread launch(int (*fn)(void *), void *p, const char *, int = 1) {
    return new std::thread(fn, p);
}
void join(Thread t) {
    if (t) {
        t->join();
        delete t;
    }
}
void sleepMS(int n) {
    std::this_thread::sleep_for(std::chrono::milliseconds(n));
}
const string save = "./";
void logmsg(string s) {
    puts(s.c_str());
    fflush(stdout);
}
#endif
bool verify = false;
struct Guard {
    Mutex &m;
    Guard(Mutex &v) : m(v) { m.lock(); }
    ~Guard() { m.unlock(); }
};
string load(string path) {
    auto f = fopen(path.c_str(), "rb");
    if (!f)
        return "";
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    rewind(f);
    string s;
    if (n > 0 && n <= 13000000) {
        s.resize(n);
        s.resize(fread(s.data(), 1, n, f));
    }
    fclose(f);
    return s;
}
