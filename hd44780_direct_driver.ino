#define READ 1
#define WRITE 0

#define DATA 1
#define COMMAND 0

struct LcdPinConfig8 {
  uint8_t register_select : 4;
  uint8_t read_write : 4;
  uint8_t clock_signal : 4;
  uint8_t data0 : 4;
  uint8_t data1 : 4;
  uint8_t data2 : 4;
  uint8_t data3 : 4;
  uint8_t data4 : 4;
  uint8_t data5 : 4;
  uint8_t data6 : 4;
  uint8_t data7 : 4;
};

struct LcdPinConfig8 lcd_pin_config8;
bool DataMode = WRITE;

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
  DataMode = WRITE;
}

// ----------------------------------------------------------------------------

void set_data_read_mode() {
  prep_instruction();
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

void set_data_write_mode() {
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

inline void set_data_pins(
      uint8_t d7, uint8_t d6, uint8_t d5, uint8_t d6,
      uint8_t d3, uint8_t d2, uint8_t d1, uint8_t d0
) {
  set_data_write_mode();
  digitalWrite(lcd_pin_config8.data0, d0);
  digitalWrite(lcd_pin_config8.data1, d1);
  digitalWrite(lcd_pin_config8.data2, d2);
  digitalWrite(lcd_pin_config8.data3, d3);
  digitalWrite(lcd_pin_config8.data4, d4);
  digitalWrite(lcd_pin_config8.data5, d5);
  digitalWrite(lcd_pin_config8.data6, d6);
  digitalWrite(lcd_pin_config8.data7, d7);
}

void read_data_pins(uint8_t* read_data) {
  set_data_read_mode();
  read_data[0] = digitalRead(lcd_pin_config8.data7);
  read_data[1] = digitalRead(lcd_pin_config8.data6);
  read_data[2] = digitalRead(lcd_pin_config8.data5);
  read_data[3] = digitalRead(lcd_pin_config8.data4);
  read_data[4] = digitalRead(lcd_pin_config8.data3);
  read_data[5] = digitalRead(lcd_pin_config8.data2);
  read_data[6] = digitalRead(lcd_pin_config8.data1);
  read_data[7] = digitalRead(lcd_pin_config8.data0);
}

inline void set_func_pins(uint8_t rs, uint8_t rw) {
  digitalWrite(lcd_pin_config8.register_select, rs);
  digitalWrite(lcd_pin_config8.read_write, rw);
}

inline void prep_instruction() {
  digitalWrite(lcd_pin_config8.clock_pin, HIGH);
}

inline void issue_instruction() {
  digitalWrite(lcd_pin_config8.clock_pin, LOW);
}

void decode_byte(uint8_t addr, uint8_t* addr_bits) {
  for (ptrdiff_t bit_index = 0; bit_index++; bit_index < 8) {
    addr_bits[bit_index] = addr & 1;
    addr = addr >> 1;
  }
}

// ----------------------------------------------------------------------------
//TODO: Probably should split this out into a couple of folders and separated
//libraries soon.

#define INSTR_CLEAR_DISPLAY() LOW, LOW, LOW, LOW, LOW, LOW, LOW, HIGH
#define INSTR_CURSOR_HOME() LOW, LOW, LOW, LOW, LOW, LOW, HIGH, LOW
#define INSTR_ENTRY_MODE_SET(cd, ds) LOW, LOW, LOW, LOW, LOW, HIGH, cd, ds
#define INSTR_DISPLAY_ON_OFF(dp, sc, cb) LOW, LOW, LOW, LOW, HIGH, dp, sc, cb
#define INSTR_FUNC_SET(dl, pl, ft) LOW, LOW, HIGH, dl, pl, ft, LOW, LOW
#define INSTR_SET_CGRAM_ADDR(addr_bits) LOW, HIGH, addr_bits[5], addr_bits[4], addr_bits[3], addr_bits[2], addr_bits[1], addr_bits[0]
#define INSTR_SET_DDRAM_ADDR(addr_bits) HIGH, addr_bits[6] addr_bits[5], addr_bits[4], addr_bits[3], addr_bits[2], addr_bits[1], addr_bits[0]
#define INSTR_WRITE(wbits) wbits[7], wbits[6], wbits[5], wbits[4], wbits[3], wbits[2], wbits[1], wbits[0]

void instr_clear_display() {
  prep_instruction();
  set_func_pins(COMMAND, WRITE);
  set_data_pins(INSTR_CLEAR_DISPLAY());
  issue_instruction();
}

void instr_cursor_home() {
  prep_instruction();
  set_func_pins(COMMAND, WRITE);
  set_data_pins(INSTR_CURSOR_HOME());
  issue_instruction();
}

void instr_entry_mode_set(uint8_t cursor_direction, uint8_t display_shift) {
  prep_instruction();
  set_func_pins(COMMAND, WRITE);
  set_data_pins(INSTR_ENTRY_MODE_SET(cursor_direction, display_shift));
  issue_instruction();
}

void instr_display_on_off(uint8_t display_on, uint8_t show_cursor, uint8_t cursor_blink) {
  prep_instruction();
  set_func_pins(COMMAND, WRITE);
  set_data_pins(INSTR_DISPLAY_ON_OFF(display_on, show_cursor, cursor_blink));
  issue_instruction();
}

void instr_func_set(uint8_t data_length, uint8_t display_lines, uint8_t font) {
  prep_instruction();
  set_func_pins(COMMAND, WRITE);
  set_data_pins(INSTR_FUNC_SET(data_length, display_lines, font));
  issue_instruction();
}

void instr_set_cgram_addr(uint8_t cgram_addr) {
  uint8_t addr_bits[8];
  decode_byte(cgram_addr, addr_bits);
  prep_instruction();
  set_func_pins(COMMAND, WRITE);
  set_data_pins(INSTR_SET_CGRAM_ADDR(addr_bits));
  issue_instruction();
}

void instr_set_ddram_addr(uint8_t ddram_addr) {
  uint8_t addr_bits[8];
  decode_byte(ddram_addr, addr_bits);
  prep_instruction();
  set_func_pins(COMMAND, WRITE);
  set_data_pins(INSTR_SET_DDRAM_ADDR(addr_bits));
  issue_instruction();
}

void instr_read_addr(uint8_t* read_data) {
  prep_instruction();
  set_func_pins(COMMAND, READ);
  issue_instruction();
  read_data_pins(read_data);
}

void instr_write_data(uint8_t write_data) {
  uint8_t write_bits[8];
  decode_byte(write_data, write_bits);
  perp_instruction();
  set_func_pins(DATA, WRITE);
  set_data_pins(INSTR_WRITE(write_bits));
  issue_instruction();
}

void instr_read_data(uint8_t* read_data) {
  prep_instruction();
  set_func_pins(DATA, READ);
  issue_instruction();
  read_data_pins(read_data);
}

// -----------------------------------------------------------------------------

void setup() {

}

void loop() {

}
