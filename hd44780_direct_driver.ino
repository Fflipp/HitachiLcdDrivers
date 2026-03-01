#define READ 1
#define WRITE 0

struct LcdPinConfig8 {
  uint8_t register_select : 4;
  uint8_t read_write_mode : 4;
  uint8_t clock_signal : 4;
  uint8_t data0 : 4;
  uint8_t data1 : 4;
  uint8_t data2 : 4;
  uint8_t data3 : 4;
  uint8_t data4 : 4;
  uint8_t data5 : 4;
  uint8_t data6 : 4;
  uint8_t data7 : 4;
  uint8_t data_mode;
};

struct LcdPinConfig8 lcd_pin_config8;

void setup_lcd_8bit(
  uint8_t rs_pin, uint8_t rw_pin, uint8_t clock_pin, uint8_t data0_pin,
  uint8_t data1_pin, uint8_t data2_pin, uint8_t data3_pin, uint8_t data4_pin,
  uint8_t data5_pin, uint8_t data6_pin, uint8_t data7_pin
) {
  lcd_pin_config8.register_select = rs_pin;
  pinMode(rs_pin, OUTPUT);
  lcd_pin_config8.read_write_mode = rw_pin;
  pinMode(rw_pin, OUTPUT);
  lcd_pin_config8.clock_signal = clock_pin;
  pinMode(clock_pin, OUTPUT);
  lcd_pin_config8.data0 = data0_pin;
  pinMode(data0_pin, OUTPUT);
  lcd_pin_config8.data1 = data1_pin;
  pinMode(data1_pin, OUTPUT);
  lcd_pin_config8.data2 = data2_pin;
  pinMode(data2_pin, OUTPUT);
  lcd_pin_config8.data3 = data3_pin;
  pinMode(data3_pin, OUTPUT);
  lcd_pin_config8.data4 = data4_pin;
  pinMode(data4_pin, OUTPUT);
  lcd_pin_config8.data5 = data5_pin;
  pinMode(data5_pin, OUTPUT);
  lcd_pin_config8.data6 = data6_pin;
  pinMode(data6_pin, OUTPUT);
  lcd_pin_config8.data7 = data7_pin;
  pinMode(data7_pin, OUTPUT);
  lcd_pin_config8.data_mode = WRITE;
}

// ----------------------------------------------------------------------------

inline void prep_instruction() {
  digitalWrite(lcd_pin_config8.clock_pin, HIGH);
}

inline void issue_instruction() {
  digitalWrite(lcd_pin_config8.clock_pin, LOW);
}

inline void prep_write() {
  prep_instruction();
  digitalWrite(lcd_pin_config8.rs_pin, HIGH);
  digitalWrite(lcd_pin_config8.rw_pin, HIGH);
}

inline void prep_read() {
  if (lcd_pin_config8.data_mode == READ) {
    return;
  }
  pinMode(lcd_pin_config8.data0, INPUT);
  pinMode(lcd_pin_config8.data1, INPUT);
  pinMode(lcd_pin_config8.data2, INPUT);
  pinMode(lcd_pin_config8.data3, INPUT);
  pinMode(lcd_pin_config8.data4, INPUT);
  pinMode(lcd_pin_config8.data5, INPUT);
  pinMode(lcd_pin_config8.data6, INPUT);
  pinMode(lcd_pin_config8.data7, INPUT);
  lcd_pin_config8.data_mode = READ;
}

inline voide prep_write() {
  prep_io();
  if (lcd_pin_config8.data_mode == WRITE) {
    return;
  }
  pinMode(lcd_pin_config8.data0, OUTPUT);
  pinMode(lcd_pin_config8.data1, OUTPUT);
  pinMode(lcd_pin_config8.data2, OUTPUT);
  pinMode(lcd_pin_config8.data3, OUTPUT);
  pinMode(lcd_pin_config8.data4, OUTPUT);
  pinMode(lcd_pin_config8.data5, OUTPUT);
  pinMode(lcd_pin_config8.data6, OUTPUT);
  pinMode(lcd_pin_config8.data7, OUTPUT);
  lcd_pin_config8.data_mode = WRITE;
}

// ----------------------------------------------------------------------------

void inst_func_set(bool data_len, bool line_mode, bool font_mode) {
  prep_instruction();
  digitalWrite(lcd_pin_config8.)
}

void set_entry_mode()


void setup() {

}

void loop() {

}
