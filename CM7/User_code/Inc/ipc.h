#ifndef IPC_H
#define IPC_H

#include "tx_api.h"

#define HSEM_ID_10 (10U) /* HW semaphore 10 for IPC */
#define HSEM_ID_11 (11U) /* HW semaphore 11 for IPC */

extern TX_SEMAPHORE ipc_semaphore;

VOID IPC_Thread(ULONG empty);
void signal_ipc_event(void);

#endif /* IPC_H */
