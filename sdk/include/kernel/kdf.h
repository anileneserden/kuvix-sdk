#ifndef KERNEL_KDF_H
#define KERNEL_KDF_H

#include <stdint.h>

#define KDF_MAGIC 0x46444B4B 

// Sürücüye teslim edilecek canlı kernel servisleri
typedef struct {
    void (*printk)(const char* fmt, ...);
    uint8_t (*inb)(uint16_t port);
    void (*outb)(uint16_t port, uint8_t data);
    void (*register_interrupt)(int irq, void (*handler)(void));
    uint32_t (*pci_read32)(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset);
    void (*pci_write32)(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset, uint32_t value);
    void* (*dma_alloc)(uint32_t size, uint32_t align);
    void* (*getDriverFunction)(const char* driver_name, const char* function_name);
} KernelAPI;

// JENERİK SÜRÜCÜ OPERASYONLARI (Her sürücü bunu dolduracak)
typedef struct {
    int (*read)(void* buffer, uint32_t size);
    int (*write)(const void* buffer, uint32_t size);
    int (*control)(const char* command, void* arg, uint32_t arg_size);
} KDF_Operations;

typedef struct {
    uint32_t magic;           // 4
    uint32_t driver_version;  // 4
    char     driver_name[32]; // 32
    uint32_t init_offset;     // 4
    uint32_t exit_offset;     // 4
    uint32_t code_size;       // 4
} __attribute__((packed)) KDF_Header;

// Çekirdeğin hafızasında kayıtlı kalacak sürücü yönetim yapısı
typedef struct {
    char name[32];
    uint32_t version;
    uint8_t* base_address;
    KDF_Operations ops;
    uint8_t active;
} KDF_DriverInstance;

static inline int strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(const unsigned char*)s1 - *(const unsigned char*)s2;
}

static int strequal(const char* s1, const char* s2) {
    if (!s1 || !s2) return 0;
    while (*s1 && *s2) {
        if (*s1 != *s2) return 0;
        s1++;
        s2++;
    }
    return (*s1 == *s2);
}

// Dışarıya sunulan çekirdek fonksiyonları
int kdf_load_driver(const char* path);
KDF_DriverInstance* kdf_find_driver(const char* name);
void kdf_list_drivers(void);

#endif