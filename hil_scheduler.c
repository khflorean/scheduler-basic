#include "hil_scheduler.h"
#include <time.h>

static long milliseconds( void )
{
    return clock() / ( CLOCKS_PER_SEC / 1000 );
}

static uint8_t TICK_HANDLER( Scheduler_HandleTypeDef *hscheduler )
{
    uint8_t return_value = FALSE;
    static uint32_t tick = milliseconds();
    static uint32_t tock;

    tock = milliseconds();

    if ((tock - tick) >= (hscheduler->tick)) /*Tick base*/
    {
        tick = tock;
        return_value = TRUE;
    }

    return return_value;
}

static void HIL_SCHEDULER_RunInitFunctions( Scheduler_HandleTypeDef *hscheduler )
{
    for (uint8_t i = 0; i < hscheduler->tasksCount; i++)
    {
        if (hscheduler->taskPtr[i].initFunc != NULL)
        {
            hscheduler->taskPtr[i].initFunc(); /* Running the init functions one single time */
        }
    }
}

void HIL_SCHEDULER_InitScheduler( Scheduler_HandleTypeDef *hscheduler )
{
    hscheduler->tasksCount = 0u;

    for (uint8_t i = 0; i < hscheduler->tasks; i++)
    {
        hscheduler->taskPtr[i].tick_counter = 0u;
        hscheduler->taskPtr[i].num_ticks = 0u;
        hscheduler->taskPtr[i].period = 0u;
        hscheduler->taskPtr[i].elapsed = 0u;
        hscheduler->taskPtr[i].stopped = FALSE;
        hscheduler->taskPtr[i].initFunc = NULL;
        hscheduler->taskPtr[i].taskFunc = NULL;
    }
}

uint8_t HIL_SCHEDULER_RegisterTask( Scheduler_HandleTypeDef *hscheduler, void (*initPtr)(void), void (*taskPtr)(void), uint32_t period )
{
    uint8_t return_value = FALSE;

    if ((hscheduler->tasks > hscheduler->tasksCount) && (FALSE == (period % hscheduler->tick)))
    {
        hscheduler->taskPtr[hscheduler->tasksCount].num_ticks = period / hscheduler->tick;
        hscheduler->taskPtr[hscheduler->tasksCount].period = period;
        hscheduler->taskPtr[hscheduler->tasksCount].initFunc = initPtr;
        hscheduler->taskPtr[hscheduler->tasksCount].taskFunc = taskPtr;

        return_value = ++(hscheduler->tasksCount);
    }

    return return_value;
}

uint8_t HIL_SCHEDULER_StopTask( Scheduler_HandleTypeDef *hscheduler, uint8_t task );
{
    uint8_t return_value = FALSE;

    if ((task > 0u) && (task <= hscheduler->tasksCount))
    {
        hscheduler->taskPtr[task - 1u].stopped = TRUE;
        return_value = TRUE;
    }
    
    return return_value;
}

uint8_t HIL_SCHEDULER_StartTask( Scheduler_HandleTypeDef *hscheduler, uint8_t task )
{
    uint8_t return_value = FALSE;

    if ((task > 0u) && (task <= hscheduler->tasksCount))
    {
        hscheduler->taskPtr[task - 1u].stopped = FALSE;
        return_value = TRUE;
    }
    
    return return_value;
}

uint8_t HIL_SCHEDULER_PeriodTask( Scheduler_HandleTypeDef *hscheduler, uint8_t task, uint32_t period )
{
    uint8_t return_value = FALSE;

    if ((task > 0u) && (task <= hscheduler->tasksCount) && (FALSE == (period % hscheduler->tick)))
    {
        hscheduler->taskPtr[task - 1u].period = period;
        return_value = TRUE;
    }
    
    return return_value;
}

void HIL_SCHEDULER_StartScheduler( Scheduler_HandleTypeDef *hscheduler )
{
    HIL_SCHEDULER_RunInitFunctions(hscheduler);
    
    uint32_t tstart = milliseconds();
    uint32_t tend;

    for (uint8_t i = 0; i < hscheduler->tasksCount; i++)
    {
        hscheduler->taskPtr[i].elapsed = tstart;
    }

    while (TRUE)
    {
        tend = milliseconds(); 
        
        if ((tend - tstart) < (hscheduler->timeout))
        {
            if (TICK_HANDLER(hscheduler))
            {
                for (uint8_t i = 0; i < hscheduler->tasksCount; i++)
                {
                    (hscheduler->taskPtr[i].tick_counter)++;

                    if (hscheduler->taskPtr[i].tick_counter >= hscheduler->taskPtr[i].num_ticks)
                    {
                        scheduler->taskPtr[i].elapsed = milliseconds();
                        hscheduler->taskPtr[i].tick_counter = 0u;

                        if ((hscheduler->taskPtr[i].stopped == FALSE) && (hscheduler->taskPtr[i].taskFunc != NULL))
                        {
                            hscheduler->taskPtr[i].taskFunc(); /* Running the task function */   
                        }
                    }
                } 
            }  
        }
    }
}
