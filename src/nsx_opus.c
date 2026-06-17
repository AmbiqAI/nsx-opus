/**
 * @file nsx_opus.c
 * @author Ambiq
 * @brief NSX wrapper around the vendored Opus 1.4 encoder.
 * @version 0.1
 * @date 2026-06-15
 */

#include "nsx_opus.h"

#include "opus.h"
#include "opus_defines.h"

#include <string.h>

static int nsx_opus_map_frame_duration(nsx_opus_frame_duration_e frame_duration) {
    switch (frame_duration) {
        case NSX_OPUS_FRAME_DURATION_2P5_MS:
            return OPUS_FRAMESIZE_2_5_MS;
        case NSX_OPUS_FRAME_DURATION_5_MS:
            return OPUS_FRAMESIZE_5_MS;
        case NSX_OPUS_FRAME_DURATION_10_MS:
            return OPUS_FRAMESIZE_10_MS;
        case NSX_OPUS_FRAME_DURATION_20_MS:
            return OPUS_FRAMESIZE_20_MS;
        case NSX_OPUS_FRAME_DURATION_40_MS:
            return OPUS_FRAMESIZE_40_MS;
        case NSX_OPUS_FRAME_DURATION_60_MS:
            return OPUS_FRAMESIZE_60_MS;
        default:
            return -1;
    }
}

void nsx_opus_encoder_default_config(nsx_opus_encoder_config_t *cfg) {
    if (cfg == NULL) {
        return;
    }

    *cfg = (nsx_opus_encoder_config_t){
        .sample_rate_hz = 16000,
        .bitrate_bps = 16000,
        .frame_size = 320,
        .channels = 1,
        .complexity = 3,
        .use_vbr = false,
        .use_vbr_constraint = false,
        .application = NSX_OPUS_APPLICATION_VOIP,
        .signal = NSX_OPUS_SIGNAL_VOICE,
        .max_bandwidth = NSX_OPUS_BANDWIDTH_WIDEBAND,
        .frame_duration = NSX_OPUS_FRAME_DURATION_20_MS,
    };
}

uint32_t nsx_opus_encoder_init(
    nsx_opus_encoder_t *ctx, const nsx_opus_encoder_config_t *cfg) {
    int opus_error = OPUS_OK;
    int frame_duration = 0;
    OpusEncoder *encoder = NULL;

    if (ctx == NULL || cfg == NULL || cfg->sample_rate_hz == 0 || cfg->channels == 0 ||
        cfg->frame_size == 0) {
        return NSX_OPUS_STATUS_BAD_ARG;
    }

    frame_duration = nsx_opus_map_frame_duration(cfg->frame_duration);
    if (frame_duration < 0) {
        return NSX_OPUS_STATUS_BAD_ARG;
    }

    memset(ctx, 0, sizeof(*ctx));
    ctx->config = *cfg;

    encoder = opus_encoder_create(
        (opus_int32)cfg->sample_rate_hz, cfg->channels, (int)cfg->application, &opus_error);
    if (encoder == NULL || opus_error != OPUS_OK) {
        return NSX_OPUS_STATUS_CREATE_FAILED;
    }

    if (opus_encoder_ctl(encoder, OPUS_SET_BITRATE((opus_int32)cfg->bitrate_bps)) != OPUS_OK ||
        opus_encoder_ctl(encoder, OPUS_SET_VBR(cfg->use_vbr ? 1 : 0)) != OPUS_OK ||
        opus_encoder_ctl(encoder, OPUS_SET_VBR_CONSTRAINT(cfg->use_vbr_constraint ? 1 : 0)) !=
            OPUS_OK ||
        opus_encoder_ctl(encoder, OPUS_SET_COMPLEXITY((int)cfg->complexity)) != OPUS_OK ||
        opus_encoder_ctl(encoder, OPUS_SET_SIGNAL((int)cfg->signal)) != OPUS_OK ||
        opus_encoder_ctl(encoder, OPUS_SET_MAX_BANDWIDTH((int)cfg->max_bandwidth)) != OPUS_OK ||
        opus_encoder_ctl(encoder, OPUS_SET_EXPERT_FRAME_DURATION(frame_duration)) != OPUS_OK) {
        opus_encoder_destroy(encoder);
        return NSX_OPUS_STATUS_CONFIG_FAILED;
    }

    ctx->handle = encoder;
    return NSX_OPUS_STATUS_SUCCESS;
}

uint32_t nsx_opus_encoder_deinit(nsx_opus_encoder_t *ctx) {
    if (ctx == NULL) {
        return NSX_OPUS_STATUS_BAD_ARG;
    }
    if (ctx->handle != NULL) {
        opus_encoder_destroy((OpusEncoder *)ctx->handle);
        ctx->handle = NULL;
    }
    return NSX_OPUS_STATUS_SUCCESS;
}

uint32_t nsx_opus_encode_frame(
    nsx_opus_encoder_t *ctx, const int16_t *pcm, uint32_t pcm_samples, uint8_t *encoded,
    uint32_t encoded_capacity, uint32_t *encoded_size) {
    int ret = 0;

    if (ctx == NULL || pcm == NULL || encoded == NULL || encoded_size == NULL) {
        return NSX_OPUS_STATUS_BAD_ARG;
    }
    if (ctx->handle == NULL) {
        return NSX_OPUS_STATUS_NOT_INITIALIZED;
    }

    ret = opus_encode(
        (OpusEncoder *)ctx->handle, (const opus_int16 *)pcm, (int)pcm_samples, encoded,
        (opus_int32)encoded_capacity);
    if (ret < 0) {
        *encoded_size = 0;
        return NSX_OPUS_STATUS_ENCODE_FAILED;
    }

    *encoded_size = (uint32_t)ret;
    return NSX_OPUS_STATUS_SUCCESS;
}
