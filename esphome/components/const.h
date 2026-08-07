// I2C Register Map (matches STM32 firmware)
// Display Control Registers
#define REG_DISPLAY_DIGIT				0x10	// 0-9, 0xFF = off
#define REG_DISPLAY_BRIGHTNESS			0x11	// 0-255
#define REG_DISPLAY_MODE				0x12	// Bits: 0=on/off, 1=fade_in, 2=fade_out
#define REG_DISPLAY_VOLTAGE				0x13	// Target voltage (for PID control)

// RGB LED Control Registers
#define REG_LED_RED						0x20	// 0-255
#define REG_LED_GREEN					0x21	// 0-255
#define REG_LED_BLUE					0x22	// 0-255
#define REG_LED_BRIGHTNESS				0x23	// Master brightness 0-255
#define REG_LED_MODE					0x24	// LED mode

// System Registers
#define REG_I2C_ADDR_SET				0xF0	// Write new I2C address (0x08-0x77)
#define REG_I2C_ADDR_GET				0xF1	// Read current I2C address
#define REG_I2C_ADDR_RESET				0xF2	// Reset to default address
#define REG_STATUS						0xF3	// Status flags
#define REG_VERSION						0xFE	// Firmware version
#define REG_DEVICE_ID					0xFF	// Device ID

// Display mode bits
#define DISPLAY_ON_POS					(0U)
#define DISPLAY_ON_MSK					(0x1UL << DISPLAY_ON_POS)
#define DISPLAY_ON						DISPLAY_ON_MSK
#define EFFECT_NOFADE					(0x00)
#define EFFECT_FADE_IN_POS				(1U)
#define EFFECT_FADE_IN_MSK				(0x1UL << EFFECT_FADE_IN_POS)
#define EFFECT_FADE_IN					EFFECT_FADE_IN_MSK
#define EFFECT_FADE_OUT_POS				(2U)
#define EFFECT_FADE_OUT_MSK				(0x1UL << EFFECT_FADE_OUT_POS)
#define EFFECT_FADE_OUT					EFFECT_FADE_OUT_MSK
#define EFFECT_CROSSFADE				(EFFECT_FADE_IN | EFFECT_FADE_OUT)