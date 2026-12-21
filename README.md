# IDF A2DP Example Project

This ESP-IDF example project demonstrates how to use the [A2DP library](https://github.com/pschatzmann/ESP32-A2DP) and the [AudioTools library](https://github.com/pschatzmann/arduino-audio-tools) to build a simple Bluetooth speaker (A2DP sink).

With ESP-IDF 6.1 or later it registers two decoders, so the phone can negotiate either codec:

- **AAC** via [codec-helix](https://github.com/pschatzmann/codec-helix)
- **SBC** via [codec-sbc](https://github.com/pschatzmann/codec-sbc)

On older ESP-IDF versions the built-in SBC codec is used. See the wiki page [Custom Codecs](https://github.com/pschatzmann/ESP32-A2DP/wiki/Custom-Codecs) for details.

## Requirements

- ESP-IDF 6.1 or later for AAC (tested with 6.0.x for SBC only, and 6.1.1)
- The output is an ES8388 board (`AudioBoardStream(AudioKitEs8388V1)`). For a plain I2S DAC (e.g. PCM5102A) use `I2SStream` and set your pins in `main/main.cpp`.

## Install

The libraries are git submodules in `components/`, so clone recursively:

    git clone --recurse-submodules https://github.com/pschatzmann/idf-example-a2dp

If you already cloned without submodules:

    git submodule update --init

Components: ESP32-A2DP, arduino-audio-tools, arduino-audio-driver, codec-sbc, codec-helix.

## Build

Source your ESP-IDF, e.g.

    source ~/.espressif/v6.1.1/esp-idf/export.sh

and build

    idf.py build

To build against several ESP-IDF versions, adjust the paths in `test_all_idf.sh` and run it.

## sdkconfig

The committed `sdkconfig` already contains the required Bluedroid settings (Component config > Bluetooth > Bluedroid Options):

    CONFIG_BT_ENABLED=y
    CONFIG_BT_BLUEDROID_ENABLED=y
    CONFIG_BT_CLASSIC_ENABLED=y
    CONFIG_BT_A2DP_ENABLE=y
    CONFIG_BT_A2DP_USE_EXTERNAL_CODEC=y
    CONFIG_BT_A2DP_CODEC_AAC_ENABLED=y
    CONFIG_BT_A2DP_SEP_NUM_MAX=2          # >= number of add_decoder() calls
    CONFIG_BTDM_CTRL_MODE_BTDM=y

The sdkconfig is set to a 2 MB flash: change `CONFIG_ESPTOOLPY_FLASHSIZE_*` to match your board.

## Checking the active codec

The serial log shows the negotiated codec: `codec type 2` is AAC, `codec type 0` is SBC. At boot both stream endpoints should be registered:

    register_stream_endpoint(codec type 0, seid 0) = 0
    register_stream_endpoint(codec type 2, seid 1) = 0

Changing the codec in the Android developer options makes the phone reconnect. This is expected.

## Troubleshooting

- `sbc.h: No such file or directory`: `codec-sbc` and `codec-helix` must be listed in `REQUIRES` in `main/CMakeLists.txt` (done there for IDF >= 6.1).
- No AAC: AAC stream endpoints need ESP-IDF 6.1 or later; with older versions SBC is negotiated.
