#include <Arduino.h>
#include <U8g2lib.h>

#ifdef U8X8_HAVE_HW_SPI
#include <SPI.h>
#endif
#ifdef U8X8_HAVE_HW_I2C
#include <Wire.h>
#endif
#define SDA_PIN 5
#define SCL_PIN 6

#include <WiFi.h>
#include <WebServer.h>

U8G2_SSD1306_72X40_ER_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

const char* ssid = "Test";
const char* password = "Test1234";

// Web server stuff
WebServer server(80);
String sporocilo = "";

void handleRoot() {
	String html = "<!DOCTYPE html><html><body>";
	html += "<h2>Enter your name</h2>";
	html += "<form action=\"/submit\" method=\"GET\">";
	html += "Sporocilo: <input type=\"text\" name=\"name\">";
	html += "<input type=\"submit\" value=\"Submit\">";
	html += "</form>";
	html += "</body></html>";
	server.send(200, "text/html", html);
}

void handleSubmit() {
	String response = "<!DOCTYPE html><html><body>";

	if (server.hasArg("name")) {
		if(sporocilo.length() > 60) {
			response += "<h2>Message too big</h2>";
		} else {
			sporocilo = server.arg("name");
			response += "<h2>Hello, " + sporocilo + "!</h2>";
		}
	} else {
		response += "<h2>No message</h2>";
	}

	response += "<a href=\"/\">Go Back</a>";
	response += "</body></html>";
	server.send(200, "text/html", response);

	u8g2.clearBuffer();
	for (int i = 0; i < (sporocilo.length() + 11) / 12; i++) {
		String line = sporocilo.substring(i * 12, (i + 1) * 12);
		u8g2.setCursor(0, 8 * (i + 1));
		u8g2.print(line);
	}

	u8g2.sendBuffer();
}

void setup() {
	WiFi.begin(ssid, password);
	while (WiFi.status() != WL_CONNECTED) {
		delay(500);
	}

	server.on("/", handleRoot);
	server.on("/submit", handleSubmit);
	server.begin();

	Wire.begin(SDA_PIN, SCL_PIN);
	u8g2.begin();

	u8g2.setFont(u8g2_font_ncenB08_tr);
	u8g2.clearBuffer();
}

void loop() {
	server.handleClient();
}