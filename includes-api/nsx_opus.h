/**
 * @file nsx_opus.h
 * @author Ambiq
 * @brief NSX wrapper around the vendored Opus 1.4 encoder.
 * @version 0.1
 * @date 2026-06-15
 *
 * @copyright Copyright (c) 2026, Ambiq Micro, Inc.
 */

#ifndef NSX_OPUS_H
#define NSX_OPUS_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    NSX_OPUS_STATUS_SUCCESS = 0,
    NSX_OPUS_STATUS_BAD_ARG = 1,
    NSX_OPUS_STATUS_CREATE_FAILED = 2,
    NSX_OPUS_STATUS_CONFIG_FAILED = 3,
    NSX_OPUS_STATUS_NOT_INITIALIZED = 4,
    NSX_OPUS_STATUS_ENCODE_FAILED = 5,
} nsx_opus_status_e;

typedef enum {
    NSX_OPUS_APPLICATION_VOIP = 2048,
    NSX_OPUS_APPLICATION_AUDIO = 2049,
    NSX_OPUS_APPLICATION_RESTRICTED_LOWDELAY = 2051,
} nsx_opus_application_e;

typedef enum {
    NSX_OPUS_SIGNAL_AUTO = -1000,
    NSX_OPUS_SIGNAL_VOICE = 3001,
    NSX_OPUS_SIGNAL_MUSIC = 3002,
} nsx_opus_signal_e;

typedef enum {
    NSX_OPUS_BANDWIDTH_NARROWBAND = 1101,
    NSX_OPUS_BANDWIDTH_MEDIUMBAND = 1102,
    NSX_OPUS_BANDWIDTH_WIDEBAND = 1103,
    NSX_OPUS_BANDWIDTH_SUPERWIDEBAND = 1104,
    NSX_OPUS_BANDWIDTH_FULLBAND = 1105,
} nsx_opus_bandwidth_e;

typedef enum {
    NSX_OPUS_FRAME_DURATION_2P5_MS = 25,
    NSX_OPUS_FRAME_DURATION_5_MS = 50,
    NSX_OPUS_FRAME_DURATION_10_MS = 100,
    NSX_OPUS_FRAME_DURATION_20_MS = 200,
    NSX_OPUS_FRAME_DURATION_40_MS = 400,
    NSX_OPUS_FRAME_DURATION_60_MS = 600,
} nsx_opus_frame_duration_e;

typedef struct {
    uint32_t sample_rate_hz;
    uint32_t bitrate_bps;
    uint16_t frame_size;
    uint8_t channels;
    uint8_t complexity;
    bool use_vbr;
    bool use_vbr_constraint;
    nsx_opus_application_e application;
    nsx_opus_signal_e signal;
    nsx_opus_bandwidth_e max_bandwidth;
    nsx_opus_frame_duration_e frame_duration;
} nsx_opus_encoder_config_t;

typedef struct {
    void *handle;
    nsx_opus_encoder_config_t config;
} nsx_opus_encoder_t;

void nsx_opus_encoder_default_config(nsx_opus_encoder_config_t *cfg);

uint32_t nsx_opus_encoder_init(
    nsx_opus_encoder_t *ctx, const nsx_opus_encoder_config_t *cfg);

uint32_t nsx_opus_encoder_deinit(nsx_opus_encoder_t *ctx);

uint32_t nsx_opus_encode_frame(
    nsx_opus_encoder_t *ctx, const int16_t *pcm, uint32_t pcm_samples, uint8_t *encoded,
    uint32_t encoded_capacity, uint32_t *encoded_size);

#ifdef __cplusplus
}
#endif

#endif
