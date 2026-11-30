#include "button-task.h"
#include "systime/systime.h"

#include <stdio.h>

#define LONG_PRESS_TIME 1000000

typedef enum {
    PRESSED,
    IF_PRESSED,
    RELEASED,
    IF_RELEASED,
} button_state_t;

button_t buttons[BUTTONS_COUNT] = {
    {"Button 1", NULL, NULL, 2, 0, 0, 0, 0, false},
    {"Button 2", NULL, NULL, 2, 0, 0, 0, 0, false}
};


void button_task_handle(void)
{
    for (uint8_t number = 0; number < BUTTONS_COUNT; number++) {
        button_t *button = &buttons[number];

        button_task_callback_t on_press_callback = button->on_press_callback;
        button_task_callback_t on_press_callback_second = button->on_press_callback_second;
        uint8_t button_pin = button->button_pin;
        bool not_pressed = platform_button_read(button_pin);

        switch (button->button_state)
        {
        case RELEASED:
            if (!not_pressed) {
                button->pressed_time = systime_us();
                button->button_state = IF_PRESSED;
                continue;
            }
            continue;

        case IF_PRESSED:
            if (not_pressed) {
                button->if_long_pressed = false;
                button->button_state = RELEASED;
                continue;
            }
            if (!not_pressed) {
                if ((systime_us() - button->pressed_time) > 20000) {
                    button->button_state = PRESSED;
                    button->counter += 1;
                }

                continue;
            }
            continue;

        case PRESSED:
            if ((systime_us() - button->pressed_time) > LONG_PRESS_TIME && !button->if_long_pressed && on_press_callback_second != NULL) {
                button->if_long_pressed = true;
                on_press_callback_second();
            }
            if (not_pressed) {
                button->unpressed_time = systime_us();
                button->button_state = IF_RELEASED;
                continue;
            }
            continue;

        case IF_RELEASED:
            if (!not_pressed) {
                button->button_state = PRESSED;
                continue;
            }
            if (not_pressed) {
                if ((systime_us() - button->unpressed_time) > 20000) {
                    if (!button->if_long_pressed) {
                        on_press_callback();
                    }
                    button->if_long_pressed = false;
                    button->button_state = RELEASED;  
                }
                continue;
            }
            continue;
        }
    }
}

bool button_task_is_pressed(void) {
        switch (buttons[0].button_state)
        {
            case RELEASED:
            case IF_PRESSED:
                return 1;
            case PRESSED:
            case IF_RELEASED:
                return 0;
        }
        return 0;
}

uint32_t button_task_get_press_count(void) {
    return buttons[0].counter;
}

void button_task_init(button_task_callback_t on_press, button_task_callback_t on_press_second, uint8_t number) {
    buttons[number].on_press_callback = on_press;
    buttons[number].on_press_callback_second = on_press_second;
    buttons[number].button_pin = buttons_pins[number];
}