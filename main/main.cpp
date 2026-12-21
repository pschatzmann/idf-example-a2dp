
#include "AudioTools.h"
#include "AudioTools/AudioCodecs/CodecSBC.h"
#include "AudioTools/AudioCodecs/CodecAACHelix.h"
#include "AudioTools/AudioLibs/AudioBoardStream.h"
#include "BluetoothA2DPSink.h"
#include "A2DPDecoderSBC.h"
#include "A2DPDecoderAAC.h"

AudioBoardStream kit(AudioKitEs8388V1);
BluetoothA2DPSink a2dp_sink(kit);

SBCDecoder sbc_decoder;
A2DPDecoderSBC a2dp_sbc(sbc_decoder);

AACDecoderHelix aac_decoder;
A2DPDecoderAAC a2dp_aac(aac_decoder);

void setup(){
  a2dp_sink.add_decoder(a2dp_sbc);
  a2dp_sink.add_decoder(a2dp_aac);
  a2dp_sink.set_volume(100);
  a2dp_sink.start("MyMusic");
}

void loop(){
   a2dp_sink.delay_ms( 500 ); // or use vTaskDelay()
}

#if !defined(CONFIG_AUTOSTART_ARDUINO) || !CONFIG_AUTOSTART_ARDUINO
extern "C" void app_main(void){
#if !CONFIG_AUTOSTART_ARDUINO && defined(ARDUINO)
  initArduino();
#endif
  setup();
  while(true){
    loop();
  }
}
#endif
