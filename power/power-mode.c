/*
 * Copyright (C) 2020 The LineageOS Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <fcntl.h>
#include <unistd.h>

#include <hardware/power.h>

#define BATTERY_SAVER_NODE "/sys/module/battery_saver/parameters/enabled"

/* Values from power-common.h of the QTI power HAL. */
#define HINT_HANDLED 0
#define HINT_NONE (-1)

/* Overrides the weak definition in the QTI power HAL. */
int power_hint_override(power_hint_t hint, void* data) {
    int fd;

    if (hint != POWER_HINT_LOW_POWER) {
        return HINT_NONE;
    }

    fd = open(BATTERY_SAVER_NODE, O_WRONLY);
    if (fd >= 0) {
        /* The HAL passes NULL data when battery saver is turned off. */
        write(fd, data ? "Y" : "N", 1);
        close(fd);
    }
    return HINT_HANDLED;
}
