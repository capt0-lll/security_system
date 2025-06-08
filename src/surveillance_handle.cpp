#include "surveillance_handle.h"
#include "Arduino.h"

surveillance_status_t surveillance_handle::begin()
{

    camera_config_t config;

    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer   = LEDC_TIMER_0;

    config.pin_pwdn     = 32;
    config.pin_reset    = -1;
    config.pin_xclk     = 0;
    config.pin_sccb_sda = 26;
    config.pin_sccb_scl = 27;

    config.pin_d7       = 35;
    config.pin_d6       = 34;
    config.pin_d5       = 39;
    config.pin_d4       = 36;
    config.pin_d3       = 21;
    config.pin_d2       = 19;
    config.pin_d1       = 18;
    config.pin_d0       = 5;

    config.pin_vsync    = 25;
    config.pin_href     = 23;
    config.pin_pclk     = 22;

    config.xclk_freq_hz = 20000000;
    config.pixel_format = PIXFORMAT_JPEG;
    config.frame_size   = FRAMESIZE_VGA;
    config.jpeg_quality = 12;
    config.fb_count     = 1;
    config.fb_location  = CAMERA_FB_IN_PSRAM;
    config.grab_mode    = CAMERA_GRAB_WHEN_EMPTY;

    esp_err_t err = esp_camera_init(&config);
    if (err != ESP_OK)
    {
        Serial.printf("Camera init failed: 0x%x (%s)\n", err, esp_err_to_name(err));
        return SURVEILLANCE_CAM_ERROR;
    }

    Serial.println("Camera initialized successfully");

    server.on("/", HTTP_GET, [this]() {
        Serial.println("HTTP GET / - start_stream called");
        this->start_stream();
    });

    server.begin();
    Serial.println("HTTP server started on port 80");
    return SURVEILLANCE_OK;
}

void surveillance_handle::handle_client()
{
    server.handleClient();
}

void surveillance_handle::start_stream()
{
    WiFiClient c = server.client();
    if (!c || !c.connected()) {
        Serial.println("No HTTP client connected.");
        return;
    }

    client = c; // valid copy of connected client
    is_streaming = true;
    last_frame_time_ms = millis();

    Serial.println("Client connected - streaming started");

    String response = "HTTP/1.1 200 OK\r\n"
                      "Content-Type: multipart/x-mixed-replace; boundary=frame\r\n"
                      "\r\n";
    client.print(response);
}

surveillance_status_t surveillance_handle::send_frame()
{
    if (!is_streaming || !client.connected()) {
        client.stop();
        is_streaming = false;
        return SURVEILLANCE_WEB_ERROR;
    }

    uint32_t current_time_ms = millis();
    if (current_time_ms - last_frame_time_ms >= frame_interval_ms) {
        camera_fb_t *fb = esp_camera_fb_get();
        if (!fb) {
            Serial.println("Camera capture failed");
            is_streaming = false;
            client.stop();
            return SURVEILLANCE_CAM_ERROR;
        }

        last_frame_time_ms = current_time_ms;

        client.printf("--frame\r\nContent-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n", fb->len);
        client.write(fb->buf, fb->len);
        client.print("\r\n");

        esp_camera_fb_return(fb);

    }

    return SURVEILLANCE_OK;
}
