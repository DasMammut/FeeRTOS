/* Documentation-only example. Compiled for ATmega4809, not executed. */
#include <stdint.h>
#include "FeeRTOS.h"
#include "FeeRTOS_Heap.h"
#include "FeeRTOS_Mailbox.h"
#include "FeeRTOS_Mutex.h"
#include "FeeRTOS_Semaphore.h"
#include "FeeRTOS_Timer.h"

static TFeeRTOS_SemaphoreHandle sample_ready;
static TFeeRTOS_MutexHandle sample_lock;
static TFeeRTOS_MailboxHandle latest_sample;
static uint8_t sample;

static void signal_sample(void *arg)
{
    (void)arg;
    FeeRTOS_SemaphoreGive(sample_ready);
}

static void consumer(void *arg)
{
    (void)arg;
    for (;;) {
        FeeRTOS_SemaphoreTake(sample_ready);
        FeeRTOS_MutexLock(sample_lock);
        ++sample;
        FeeRTOS_MailboxPost(latest_sample, &sample);
        FeeRTOS_MutexUnlock(sample_lock);
        FeeRTOS_Yield();
    }
}

static void producer(void *arg)
{
    (void)arg;
    uint8_t *copy = FeeRTOS_Malloc(sizeof(*copy));
    for (;;) {
        if (copy != NULL) {
            FeeRTOS_MutexLock(sample_lock);
            FeeRTOS_MailboxPeek(latest_sample, copy);
            FeeRTOS_MutexUnlock(sample_lock);
        }
        FeeRTOS_Delay(100);
    }
}

/* Call at boot. Release partial allocations if setup fails. */
bool example_setup(void)
{
    TFeeRTOS_TaskHandle first = NULL;
    TFeeRTOS_TaskHandle second = NULL;
    FeeRTOS_Init();
    sample_ready = FeeRTOS_CreateSemaphore(0, 4);
    sample_lock = FeeRTOS_CreateMutex();
    latest_sample = FeeRTOS_CreateMailbox(sizeof(sample));
    if (sample_ready != NULL && sample_lock != NULL && latest_sample != NULL) {
        FeeRTOS_MailboxPost(latest_sample, &sample);
        first = FeeRTOS_CreateTask(consumer, NULL, 160, TASK_PRIORITY_HIGH);
        second = FeeRTOS_CreateTask(producer, NULL, 160, TASK_PRIORITY_LOW);
        if (first != NULL && second != NULL &&
            FeeRTOS_CreateTimer(50, signal_sample, NULL, true) != NULL) {
            return true;
        }
    }

    FeeRTOS_DeleteTask(second);
    FeeRTOS_DeleteTask(first);
    FeeRTOS_DeleteMailbox(latest_sample);
    FeeRTOS_DeleteMutex(sample_lock);
    FeeRTOS_DeleteSemaphore(sample_ready);
    return false;
}
