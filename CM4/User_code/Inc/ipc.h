#ifndef IPC_H
#define IPC_H

#define HSEM_ID_10 (10U) /* HW semaphore 10 for IPC */
#define HSEM_ID_11 (11U) /* HW semaphore 11 for IPC */

void signal_ipc_event(void);
void process_ipc_event(void);

#endif /* IPC_H */
