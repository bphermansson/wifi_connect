#ifndef ESPECTRE_HANDLER_H
#define ESPECTRE_HANDLER_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void espectre_init(void);
bool espectre_setup(void);
void espectre_loop(void);

#ifdef __cplusplus
}
#endif

#endif
