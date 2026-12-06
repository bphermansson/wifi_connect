#ifndef INITIALISE_WIFI_H
#define INITIALISE_WIFI_H

/* Initializes and starts station mode with SmartConfig. NVS must be initialized first. */
void initialise_wifi(void);

/* Prepare Wi-Fi without starting it, allowing other event handlers to register. */
void prepare_wifi(void);
void start_wifi(void);

#endif // INITIALISE_WIFI_H
