#ifndef STATS_API_H
#define STATS_API_H

// Read-only stats page for NerdMiner: GET http://<miner-ip>:8080/stats
// Nothing here can change any setting. Call stats_api_process() from loop().
void stats_api_process(void);

#endif // STATS_API_H
