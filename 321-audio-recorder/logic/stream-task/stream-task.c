#include <stddef.h>

#include "stream-task/stream-task.h"
#include "platform/platform.h"

static stream_task_callback_t on_frame_callback;
static stream_state_t stream_state;

static uint8_t bits;

static uint16_t frame_number;
static uint32_t total_frames;
static uint32_t total_samples;

static stream_header_t header;

void stream_task_init(stream_task_callback_t on_frame) {
    on_frame_callback = on_frame;
    stream_state = STREAM_STATE_IDLE;
    return;
}

bool stream_task_start(uint8_t requested_bits) {
    bits = requested_bits;

    frame_number = 0;
    total_frames = 0;
    total_samples = 0;

    if (!platform_stream_start(requested_bits)) {
        return false;
    }

    stream_state = STREAM_STATE_RUN;
    return true;
}


void stream_task_handle(void) {
    if (stream_state != STREAM_STATE_RUN) {
        return;
    }

    uint32_t samples;
    const uint8_t *data = platform_stream_next(&samples);

    if (data == NULL) {
        return;
    }

    header.sync_word = STREAM_SYNC_WORD;
    header.number = frame_number;
    header.count = samples;

    uint32_t bytes = samples * (bits / 8);

    on_frame_callback(&header, data, bytes);

    platform_stream_release();

    frame_number++;
    total_frames++;
    total_samples += samples;
}

void stream_task_stop(void) {
    platform_stream_stop();
    stream_state = STREAM_STATE_IDLE;
    return;
}

stream_state_t stream_task_get_state(void) {
    return stream_state;
}

uint8_t stream_task_get_bits(void) {
    return bits;
}

uint32_t stream_task_get_frames(void) {
    return total_frames;
}

uint32_t stream_task_get_samples(void) {
    return total_samples;
}

uint32_t stream_task_get_overruns(void) {
    return platform_stream_overruns();
}