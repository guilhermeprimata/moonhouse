#ifndef MHS_HAL_H
#define MHS_HAL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "mhs/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MHS_DISP_W 240u
#define MHS_DISP_H 240u
#define MHS_DEFAULT_SAMPLE_RATE 44118u

typedef void (*mhs_audio_cb_t)(float *out_lr, uint32_t frames, void *user);

typedef enum {
    MHS_EVT_NONE = 0,
    MHS_EVT_BTN_DOWN,
    MHS_EVT_BTN_UP,
    MHS_EVT_KEY_DOWN,
    MHS_EVT_KEY_UP,
    MHS_EVT_ENC_DELTA
} mhs_event_type_t;

typedef struct {
    mhs_event_type_t type;
    uint16_t         code;
    int16_t          value;
    uint32_t         time_us;
} mhs_input_event_t;

typedef enum {
    MHS_MIDI_USB = 0,
    MHS_MIDI_TRS = 1
} mhs_midi_port_t;

/* Audio */
uint32_t mhs_hal_audio_sample_rate(void);
bool     mhs_hal_audio_start(mhs_audio_cb_t cb, uint32_t sample_rate, uint32_t block_frames, void *user);
void     mhs_hal_audio_stop(void);

/* Display */
uint16_t *mhs_hal_display_framebuffer(void);
void      mhs_hal_display_flush_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h);

/* Input & LEDs */
bool mhs_hal_input_poll(mhs_input_event_t *out_evt);
void mhs_hal_led_set_level(uint16_t id, uint8_t level);

/* MIDI */
size_t mhs_hal_midi_send(mhs_midi_port_t port, const uint8_t *data, size_t len);
size_t mhs_hal_midi_recv(mhs_midi_port_t port, uint8_t *dst, size_t max_len);

/* Persistent Flash A/B storage */
size_t mhs_hal_storage_sector_size(void);
size_t mhs_hal_storage_slot_count(void);
bool   mhs_hal_storage_read(uint32_t slot, uint32_t offset, void *dst, size_t len);
bool   mhs_hal_storage_erase_slot(uint32_t slot);
bool   mhs_hal_storage_write(uint32_t slot, uint32_t offset, const void *src, size_t len);

/* Time & Diagnostics */
uint32_t mhs_hal_time_us(void);
uint32_t mhs_hal_cycles_now(void);
uint8_t  mhs_hal_cpu_load_pct(void);

#ifdef __cplusplus
}
#endif

#endif /* MHS_HAL_H */
