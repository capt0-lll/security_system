#pragma once
#include "esp_camera.h"
#include "WebServer.h"

const uint8_t FRAMES_PER_SECOND = 30;

typedef enum
{
    SURVEILLANCE_OK = 0,
    SURVEILLANCE_CAM_ERROR,
    SURVEILLANCE_WEB_ERROR,
    SURVEILLANCE_ERROR,
} surveillance_status_t;

class surveillance_handle
{
public:
    surveillance_handle() = default;
    surveillance_status_t begin();
    surveillance_status_t send_frame();
    void handle_client();
    void start_stream();

private:
   
    WebServer server{80};
    WiFiClient client;
    bool is_streaming = false;
    uint32_t last_frame_time_ms = 0;
    uint16_t frame_interval_ms = 1000 / FRAMES_PER_SECOND;
};
void fuck();