#ifndef DE_API_H
#define DE_API_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma pack(push, 1)

typedef void* (*de_get_driver_fn_t)(const char* driver_name, const char* function_name);

typedef int (*de_get_value_fn_t)(const char* driver_name, const char* key, void* out_val, uint32_t out_size);

typedef struct {
    int screen_width;
    int screen_height;

    // Temel Çizim İşlevleri
    void (*put_pixel)(int x, int y, uint32_t color);
    void (*draw_rect)(int x, int y, int w, int h, uint32_t color);
    void (*fill_round_rect)(int x, int y, int w, int h, int r, uint32_t color);
    void (*fill_round_rect4)(int x, int y, int w, int h, int rtl, int rtr, int rbl, int rbr, uint32_t color);
    void (*draw_text)(int x, int y, const char* text, uint32_t color);
    void (*clear_screen)(uint32_t color);
    void (*update_display)(void);

    // Sistem ve Log İşlevleri
    void (*log)(const char* msg);

    de_get_driver_fn_t getDriverFunction;
    de_get_value_fn_t     getValue;

    int (*render_kbi)(int x, int y, const char* filepath);

    int (*create_file)(const char* path, const char* content, uint32_t size);
    int (*read_file)(const char* path, char* buffer, uint32_t max_size);

    void (*dmg_union_replace)(int x1, int y1, int x2, int y2);

    int (*get_file_count)(const char* path);
    int (*get_file_name_at)(const char* path, int index, char* dest_name, int max_len);

    int (*exec)(const char* path);

    int (*create_window)(int x, int y, int w, int h);

    int (*ksprintf)(char* str, unsigned long size, const char* format, ...);

    size_t (*strlen)(const char* str);
    int (*strcmp)(const char* s1, const char* s2);
    int (*strncmp)(const char* s1, const char* s2, size_t n);
    char* (*strrchr)(const char* s, int c);

    void (*exit_de)(void);
} DE_API;

#pragma pack(pop)

#ifdef __cplusplus
}
#endif

#endif // DE_API_H