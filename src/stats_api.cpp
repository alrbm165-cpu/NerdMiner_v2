// Read-only stats endpoint for NerdMiner.
// GET http://<miner-ip>:8080/stats  ->  small JSON with the miner's numbers.
// There are no write endpoints: it cannot change the pool, wallet or Wi-Fi.

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "stats_api.h"

#define STATS_API_PORT 8080

// Counters owned by mining.cpp
extern uint32_t templates;
extern uint32_t totalKHashes;
extern uint32_t elapsedKHs;   // kilo-hashes done in the last second
extern uint64_t upTime;       // seconds
extern uint32_t shares;
extern uint32_t valids;       // valid blocks found
extern double   best_diff;

static WebServer *s_server = nullptr;

static void handleStats()
{
  char body[400];
  uint32_t up = (uint32_t)upTime;
  double avgKhs = (up > 0) ? ((double)totalKHashes / (double)up) : 0.0;

  snprintf(body, sizeof(body),
           "{\"khs\":%u,\"khs_avg\":%.1f,\"shares\":%u,\"valids\":%u,"
           "\"templates\":%u,\"best_diff\":%.0f,\"uptime_s\":%u,"
           "\"temp_c\":%.0f,\"rssi\":%d,\"free_heap\":%u}",
           (unsigned)elapsedKHs, avgKhs, (unsigned)shares, (unsigned)valids,
           (unsigned)templates, best_diff, (unsigned)up,
           (double)temperatureRead(), (int)WiFi.RSSI(), (unsigned)ESP.getFreeHeap());

  s_server->sendHeader("Cache-Control", "no-store");
  s_server->send(200, "application/json", body);
}

static void handleNotFound()
{
  s_server->send(404, "text/plain", "not found");
}

void stats_api_process(void)
{
  if (s_server == nullptr)
  {
    // Start only once Wi-Fi is up, so it never clashes with the setup portal (port 80).
    if (WiFi.status() != WL_CONNECTED) return;
    s_server = new WebServer(STATS_API_PORT);
    s_server->on("/stats", HTTP_GET, handleStats);
    s_server->onNotFound(handleNotFound);
    s_server->begin();
    Serial.printf("[STATS] http://%s:%d/stats\n", WiFi.localIP().toString().c_str(), STATS_API_PORT);
  }
  s_server->handleClient();
}
