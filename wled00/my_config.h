#pragma once

/*
 * Welcome!
 * You can use the file "my_config.h" to make changes to the way WLED is compiled!
 * It is possible to enable and disable certain features as well as set defaults for some runtime changeable settings.
 *
 * How to use:
 * PlatformIO: Just compile the unmodified code once! The file "my_config.h" will be generated automatically and now you can make your changes.
 *
 * ArduinoIDE: Make a copy of this file and name it "my_config.h". Go to wled.h and uncomment "#define WLED_USE_MY_CONFIG" in the top of the file.
 *
 * DO NOT make changes to the "my_config_sample.h" file directly! Your changes will not be applied.
 */

// uncomment to force the compiler to show a warning to confirm that this file is included
//#warning **** my_config.h: Settings from this file are honored ****

/* Uncomment to use your WIFI settings as defaults
  //WARNING: this will hardcode these as the default even after a factory reset
*/

#define CLIENT_SSID "Get_Off_My_LAN"
#define CLIENT_PASS ""

// in platformio.ini target add -D LABOPS_<target>
// and define remaining config options here
#ifdef LABOPS_DESK
    #define MDNS_NAME "desk"
#endif

#ifdef LABOPS_ANJUNA_LIGHT
    #define MDNS_NAME "anjuna_light"
#endif

#ifdef LABOPS_RACK_CONTROLLER
    #define MDNS_NAME "rack_controller"
    #define RACK_CONTROLLER_PWM_PINS 12,14,15
    #define RACK_CONTROLLER_TACH_PINS 12,14,15
    //#define RACK_CONTROLLER_FAN_CURVE "linear" // TODO: different fan curves
    //#define RACK_CONTROLLER_PWM_MIN "20" // minimum PWM value
    //#define RACK_CONTROLLER_ALLOW_FAN_STOP false // whether to allow the fan to stop
    //#define RACK_CONTROLLER_TEMP_MIN 50 // bottom of fan curve, temperature in Celsius
    //#define RACK_CONTROLLER_TEMP_MAX 80 // top of fan curve, temperature in Celsius
    //#define RACK_CONTROLLER_GRAFANA_URL ""
    //#define RACK_CONTROLLER_GRAFANA_KEY ""
    //#define RACK_CONTROLLER_PROMETHEUS false // whether to enable Prometheus metrics
#endif

//#define MAX_LEDS 1500       // Maximum total LEDs. More than 1500 might create a low memory situation on ESP8266.
//#define MDNS_NAME "desk"    // mDNS hostname, ie: *.local
