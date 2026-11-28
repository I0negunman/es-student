#include "block-task/block-task.h"
#include "platform/platform.h"
#include <stdlib.h>
#include <stdio.h>


block_task_callback_t callback;
uint32_t block_count;

bool block_task_start(uint32_t count, block_task_callback_t on_block) {
    if (callback != NULL) {
        return false;
    }

    callback = on_block;
    block_count = count;

    if (!platform_block_start(count)) {
        callback = NULL;
        return false;
    }

    return true;
}


void block_task_handle(void)
{

    if (callback == NULL)
        return;

    if (!platform_block_done())
        return;

    // забираем функцию и забываем о ней
    block_task_callback_t cb = callback;
    callback = NULL;

    // передаём ей готовые данные
    cb(
        platform_block_samples(),
        block_count,
        platform_block_time_us()
    );
    return;
}