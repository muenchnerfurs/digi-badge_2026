
#pragma once
#include <stdint.h>
#include <vector>


/* Interface Class 
 * Inherit this in your own class to register a callback through "add_touch_cb"
 * "handle_touch" is a virtual function and must be overriden
 * action can take three values:
 *  -  1: Touch down, finger made contact
 *  -  0: Pulling, finger is on screen
 *  - -1: Touch up: finger was removed from screen
 */
class TouchHandler {
  public:
    virtual void handle_touch(int8_t action, uint16_t x, uint16_t y) = 0;
};


class FT6336 {
  public:
  FT6336();
  void begin(uint8_t sda, uint8_t scl, uint8_t irq, uint8_t rst);
  static void IRAM_ATTR isr_handler(void* arg);
  static void task(void *p);
  void add_touch_cb(class TouchHandler* callback);
  bool touched() {return touch_down;};
  uint16_t X() { return _x; };
  uint16_t Y() { return _y; };


  private:
  uint8_t _sda;
  uint8_t _scl;
  uint8_t _irq;
  uint8_t _rst;

  volatile uint8_t isr_count;

  std::vector<class TouchHandler*> touch_callbacks;

  i2c_master_bus_config_t i2c_mst_config;
  i2c_master_bus_handle_t bus_handle;
  i2c_device_config_t dev_cfg;
  i2c_master_dev_handle_t dev_handle;

  uint16_t _x, _y;
  bool touch_down = false;
  bool old_touch = false;
  
};