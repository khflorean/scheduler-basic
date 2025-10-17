#include <stdin.h>

#ifndef TRUE
#define TRUE 1u

#ifndef FALSE
#define FALSE 0u

typedef struct _task
{
    uint32_t tick_counter;    /*Tick counter*/
    uint32_t num_ticks;       /*Number of ticks to call the task*/
    uint32_t period;          /*How often the task shopud run in ms*/
    uint32_t elapsed;         /*the current elapsed time*/
    void (*initFunc)(void);   /*pointer to init task function*/
    void (*taskFunc)(void);   /*pointer to task function*/
    uint8_t stopped;          /*Task stopped flag*/
    //Add more elements if required
}Task_TypeDef;

typedef struct _scheduler
{
    uint8_t tasks;         /*number of task to handle*/
    uint32_t tick;          /*the time base in ms*/
    uint32_t timeout;       /*the number of milliseconds the scheduler should run*/
    uint8_t tasksCount;    /*internal task counter*/
    Task_TypeDef *taskPtr;  /*Pointer to buffer for the TCB tasks*/
    //Add more elements if required
}SCHEDULER_HandleTypeDef;

void        HIL_SCHEDULER_InitScheduler( SCHEDULER_HandleTypeDef *hscheduler );

uint8_t     HIL_SCHEDULER_RegisterTask( SCHEDULER_HandleTypeDef *hscheduler, void (*initPtr)(void), void (*taskPtr)(void), uint32_t period );

uint8_t     HIL_SCHEDULER_StopTask( Scheduler_HandleTypeDef *hscheduler, uint8_t task );

uint8_t     HIL_SCHEDULER_StartTask( SCHEDULER_HandleTypeDef *hscheduler, uint8_t task );

uint8_t     HIL_SCHEDULER_PeriodTask( SCHEDULER_HandleTypeDef *hscheduler, uint8_t task, uint32_t period );

void        HIL_SCHEDULER_StartScheduler( SCHEDULER_HandleTypeDef *hscheduler );