# nsx-opus

NSX module for Opus audio encoding.

This initial intake vendors the legacy neuralSPOT Opus 1.4 source port behind a
small NSX wrapper API. The first goal is a clean, reproducible source-based
module rather than peak performance. That keeps the port easy to validate now
and easy to upgrade later to a newer upstream Opus release.

Why Opus:

- Opus is widely used in production for interactive speech/audio transport,
  including VoIP, conferencing, streaming, and WebRTC pipelines.
- The legacy neuralSPOT apps here use Opus for 16 kHz mono speech uplink.

Current scope:

- Source-based Opus 1.4 encoder port
- NSX context/config wrapper for encoder creation and frame encoding
- No Cortex-M Helium (MVE) optimization yet
- No upgrade to Opus 1.6.x yet

The next expected steps after this baseline port are:

1. Validate on-device behavior against the old app flows.
2. Decide whether to carry forward any legacy compatibility shim.
3. Add Cortex-M55/MVE-oriented optimization work.
4. Upgrade from Opus 1.4 to a newer upstream release.

## Usage

```c
#include "nsx_opus.h"

nsx_opus_encoder_t encoder;
nsx_opus_encoder_config_t cfg;
nsx_opus_encoder_default_config(&cfg);

cfg.sample_rate_hz = 16000;
cfg.channels = 1;
cfg.frame_size = 320;

nsx_opus_encoder_init(&encoder, &cfg);

uint8_t packet[256];
uint32_t packet_len = 0;
nsx_opus_encode_frame(&encoder, pcm16, cfg.frame_size, packet, sizeof(packet), &packet_len);

nsx_opus_encoder_deinit(&encoder);
```
