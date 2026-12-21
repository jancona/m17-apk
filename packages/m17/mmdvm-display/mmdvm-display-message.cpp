// mmdvm-display-message - shows a short message on the OLED set in
// MMDVM-Display's settings, for when MMDVM-Display isn't running: while the
// system shuts down, and after.
//
//   mmdvm-display-message INI LINE...
//
// Lines are centered, in large letters if they fit (10 characters). Does
// nothing if the display isn't an I2C OLED.
//
// SPDX-License-Identifier: GPL-2.0-only

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>

#include "ArduiPi_OLED_lib.h"
#include "Adafruit_GFX.h"
#include "ArduiPi_OLED.h"

static std::string trim(const std::string& s)
{
	std::string::size_type a = s.find_first_not_of(" \t\r");
	if (a == std::string::npos)
		return "";
	return s.substr(a, s.find_last_not_of(" \t\r") - a + 1U);
}

int main(int argc, char** argv)
{
	if (argc < 3) {
		::fprintf(stderr, "Usage: %s INI LINE...\n", argv[0]);
		return 2;
	}

	std::ifstream ini(argv[1]);
	if (!ini) {
		::fprintf(stderr, "%s: can't read %s\n", argv[0], argv[1]);
		return 1;
	}

	std::string section, line, display;
	int type = 3, brightness = 0;
	bool invert = false, rotate = false;
	while (std::getline(ini, line)) {
		line = trim(line);
		if (line.empty() || line[0] == '#' || line[0] == ';')
			continue;
		if (line[0] == '[') {
			section = line;
			continue;
		}
		std::string::size_type eq = line.find('=');
		if (eq == std::string::npos)
			continue;
		std::string key = trim(line.substr(0U, eq));
		std::string value = trim(line.substr(eq + 1U));
		if (section == "[General]" && key == "Display")
			display = value;
		if (section != "[OLED]")
			continue;
		if (key == "Type")
			type = ::atoi(value.c_str());
		else if (key == "Brightness")
			brightness = ::atoi(value.c_str());
		else if (key == "Invert")
			invert = ::atoi(value.c_str()) != 0;
		else if (key == "Rotate")
			rotate = ::atoi(value.c_str()) != 0;
	}

	ArduiPi_OLED oled;
	if (display != "OLED" || oled.oled_is_spi_proto(type))
		return 0;

	if (!oled.init(OLED_I2C_RESET, type)) {
		::fprintf(stderr, "%s: can't open the OLED\n", argv[0]);
		return 1;
	}

	// As in MMDVM-Display's COLED::open()
	oled.begin();
	oled.invertDisplay(invert ? 1 : 0);
	if (brightness > 0)
		oled.setBrightness(brightness);
	if (rotate) {
		oled.sendCommand(0xC0);
		oled.sendCommand(0xA0);
	}
	oled.setTextWrap(false);
	oled.setTextColor(WHITE);
	oled.clearDisplay();

	const int GAP = 4;
	int height = -GAP;
	for (int i = 2; i < argc; i++)
		height += (::strlen(argv[i]) <= 10U ? 16 : 8) + GAP;

	int y = (oled.height() - height) / 2;
	for (int i = 2; i < argc; i++) {
		int length = int(::strlen(argv[i]));
		int size = (length <= 10) ? 2 : 1;
		oled.setTextSize(size);
		oled.setCursor((oled.width() - length * 6 * size) / 2, y);
		oled.print(argv[i]);
		y += 8 * size + GAP;
	}

	oled.display();
	oled.close();

	return 0;
}
