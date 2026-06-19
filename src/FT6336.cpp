
#include "FT6336.h"

FT6336::FT6336(){
}

void FT6336::begin(uint8_t sda, uint8_t scl, uint8_t irq, uint8_t rst) {
  _sda = sda;
  _scl = scl;
  _irq = irq;
  _rst = rst;
  gpio_config_t pin_config {
    .pin_bit_mask = (1 << CTP_RST_PIN),
    .mode = GPIO_MODE_OUTPUT,
    .pull_up_en = GPIO_PULLUP_DISABLE,
    .pull_down_en = GPIO_PULLDOWN_DISABLE,
    .intr_type = GPIO_INTR_DISABLE
  };
  gpio_config(&pin_config);
  gpio_set_direction((gpio_num_t)_rst, GPIO_MODE_INPUT);
  gpio_set_pull_mode((gpio_num_t)_rst, GPIO_PULLUP_ONLY);
  gpio_input_enable((gpio_num_t)_rst);




  i2c_mst_config.clk_source = I2C_CLK_SRC_DEFAULT;
  i2c_mst_config.i2c_port = I2C_NUM_0;
  i2c_mst_config.scl_io_num = (gpio_num_t)_scl;
  i2c_mst_config.sda_io_num = (gpio_num_t)_sda;
  i2c_mst_config.glitch_ignore_cnt = 7;
  i2c_mst_config.intr_priority = 0;
  i2c_mst_config.trans_queue_depth = 16;
  i2c_mst_config.flags.enable_internal_pullup = false;
  i2c_mst_config.flags.allow_pd = false;

  dev_cfg.dev_addr_length = I2C_ADDR_BIT_LEN_7;
  dev_cfg.device_address = 0x38;
  dev_cfg.scl_speed_hz = 400000;
  
  esp_err_t err;
  err = i2c_new_master_bus(&i2c_mst_config, &bus_handle);
  if (err != ESP_OK) { log_e("new_master_bus_err: %s", esp_err_to_name(err)); }
  err = i2c_master_bus_add_device(bus_handle, &dev_cfg, &dev_handle);
  if (err != ESP_OK) { log_e("bus_add_device: %s", esp_err_to_name(err)); }

  gpio_set_level((gpio_num_t)_rst, 0);
  delay(10);
  gpio_set_level((gpio_num_t)_rst, 1);
  delay(600);

  uint8_t tx_buffer[16] = {0x00};
  uint8_t rx_buffer[256];
  // err = gpio_install_isr_service(0);
  // if (err != ESP_OK) { log_e("install_isr_service: %s", esp_err_to_name(err)); }

  // err = gpio_isr_handler_add(18, isr_handler, (void *) this);
  // if (err != ESP_OK) { log_e("gpio_isr_handler_add: %s", esp_err_to_name(err)); }

  /* Ok so it looks like this chip is doing weird undocumented things.
   * If you want to read out the first 15 (touch related) registers, this works.
   * If you want to read any *other* register, it has to be adressed individually.
   * Due to some reason, the ESP HAL some sort of bug, so you need to read two bytes,
   * and the value of interest is in the second byte.
   * After Power up, there is some sort of queue of data, which should be cleared me thinks
   */
  err = i2c_master_transmit_receive(dev_handle, tx_buffer, 1, rx_buffer, 64, 100);
  if (err != ESP_OK) { log_e("i2c_master_tx_rx: %s", esp_err_to_name(err)); }

  // clear the buffer
  printf("FT6336 registers:");
  for (uint16_t i = 0; i < 64; i++) {
    if (i % 16 == 0) printf("\n");
    printf("%02X ", rx_buffer[i]);
  }
  printf("\n");

  err = gpio_install_isr_service(0);
  if (err != ESP_OK) { log_e("install_isr_service: %s", esp_err_to_name(err)); }

  err = gpio_isr_handler_add((gpio_num_t)_irq, FT6336::isr_handler, (void *) this);
  if (err != ESP_OK) { log_e("gpio_isr_handler_add: %s", esp_err_to_name(err)); }

  xTaskCreatePinnedToCore(FT6336::task, "touch_task", 8*1024-8, (void *)this, 3, NULL, 0);
}

/*
  Doing some hacking by using pointer to class objects to be able to treat this
  static function like a member function
*/
void FT6336::task(void* p) {
  FT6336 * ts = (FT6336 *)p;
  uint8_t tx_buffer[2] = {0x00, 0x00};
  uint8_t rx_buffer[16];
  for(;;) {
    if (ts->isr_count > 0) {
      esp_err_t err;
      err = i2c_master_transmit_receive(ts->dev_handle, tx_buffer, 1, rx_buffer, 16, 100);
      if (err != ESP_OK) { log_e("i2c_master_tx_rx: %s", esp_err_to_name(err)); }
      if (rx_buffer[2] > 0) {
        // printf("FT6336 Touch registers: ");  // Debug
        // for (uint8_t i = 0; i < 16; i++) printf("%02X ", rx_buffer[i]);
        // printf("\n");

        // hardcoded rotation
        ts->_x = 240 - ((rx_buffer[3] & 0x0F) << 8 | rx_buffer[4]);
        ts->_y = 320 - ((rx_buffer[5] & 0x0F) << 8 | rx_buffer[6]);
        //printf("X:%4u Y: %4u\n", ts->_x, ts->_y); // Debug

        ts->touch_down = true;
        if (ts->old_touch == false) {
          //printf("Touch Down!\n");  // debug
          for (auto cb : ts->touch_callbacks) {
            (*cb).handle_touch(1, ts->_x, ts->_y);
          }
          ts->old_touch = true;
        } else {
          for (auto cb : ts->touch_callbacks) {
            (*cb).handle_touch(0, ts->_x, ts->_y);
          }
        }
        vTaskDelay(25);
        continue; // jump back to the start of the for loop
      }
    } 

    ts->touch_down = false;
    if (ts->old_touch == true) {
      //printf("Touch Up!\n");    // debug
      for (auto cb : ts->touch_callbacks) {
        (*cb).handle_touch(-1, ts->_x, ts->_y);
      }
      ts->old_touch = false;
    }
    vTaskDelay(25);
  }
}

void FT6336::add_touch_cb(class TouchHandler* callback) {
  touch_callbacks.push_back(callback);
}

void FT6336::isr_handler(void *arg) {
  FT6336 * c = (FT6336 *)arg;
  c->isr_count += 1;
}
