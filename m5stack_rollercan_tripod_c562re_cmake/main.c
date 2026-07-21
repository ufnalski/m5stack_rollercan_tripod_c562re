/**
 ******************************************************************************
 * file           : main.c
 * brief          : Main program body
 *                  Calls target system initialization then loop in main.
 ******************************************************************************
 *
 * Copyright (c) 2025 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "rollercan.h"
#include "stm32c5xx_hal.h"
#include <stdio.h>

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/

#define SERIAL_PLOTTER_PERIOD 4
#define STEP_CHANGE_TIME_POINT 5000

#define DETENT_STEP 15.0f // deg
#define DETENT_WIDTH 2.5f // deg

// Choose only one!
#define PID_TEST
// #define HAPTIC_TEST

/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

uint8_t tripod[3] = {[TRIPOD_LEG_A_IDX] = TRIPOD_LEG_A_CAN_ID,
                     [TRIPOD_LEG_B_IDX] = TRIPOD_LEG_B_CAN_ID,
                     [TRIPOD_LEG_C_IDX] = TRIPOD_LEG_C_CAN_ID};
float home_position[3] = {[TRIPOD_LEG_A_IDX] = 61.0f,
                          [TRIPOD_LEG_B_IDX] = 151.0f,
                          [TRIPOD_LEG_C_IDX] = 217.0f};
// float home_position[3] = {[TRIPOD_LEG_A_IDX] = 0.0f,
//                           [TRIPOD_LEG_B_IDX] = 0.0f,
//                           [TRIPOD_LEG_C_IDX] = 0.0f};
float pid_gains[3][3] = {
    [TRIPOD_LEG_A_IDX] = {15.0f, 0.02f, 500.0f},
    [TRIPOD_LEG_B_IDX] = {15.0f * 10, 0.02f * 10, 500.0f * 10},
    [TRIPOD_LEG_C_IDX] = {15.0f / 4.0f, 0.02f, 500.0f}};
float motor_position[3];
hal_uart_handle_t *huart2;
uint32_t UartSoftTimer;
float serial_plotter_time;
char serial_plotter_str[64];
uint16_t serial_plotter_size;
uint8_t step_change = 0;
uint8_t led_toggle_decimation = 0;

/* Private functions prototype -----------------------------------------------*/

/**
 * brief:  The application entry point.
 * retval: none but we specify int to comply with C99 standard
 */
int main(void) {
  /** System Init: this code placed in targets folder initializes your system.
   * It calls the initialization (and sets the initial configuration) of the
   * peripherals. You can use STM32CubeMX to generate and call this code or not
   * in this project. It also contains the HAL initialization and the initial
   * clock configuration.
   */
  if (mx_system_init() != SYSTEM_OK) {
    return (-1);
  } else {
    /*
     * You can start your application code here
     */

    tripod_can_config();

    for (uint8_t i = 0; i < 3; i++) {
      ask_for_id(tripod[i]);
      enable_operation(tripod[i]);
      set_position_mode(tripod[i]);

      stop_motor(tripod[i]);
      set_motor_position_pid_kp(tripod[i], pid_gains[i][0]);
      set_motor_position_pid_ki(tripod[i], pid_gains[i][1]);
      set_motor_position_pid_kd(tripod[i], pid_gains[i][2]);

      set_motor_position(tripod[i], home_position[i]);
      start_motor(tripod[i]);
    }

    UartSoftTimer = HAL_GetTick();
    huart2 = mx_usart2_uart_gethandle();

#ifdef HAPTIC_TEST
    set_motor_position(TRIPOD_LEG_B_CAN_ID, 0.0f);
#endif

    while (1) {

#ifdef PID_TEST

      if ((HAL_GetTick() > STEP_CHANGE_TIME_POINT) && (step_change == 0)) {
        step_change = 1;
        for (uint8_t i = 0; i < 3; i++) {
          set_motor_position(tripod[i], home_position[i] + 100.0f);
        }
      }

      if (HAL_GetTick() - UartSoftTimer > SERIAL_PLOTTER_PERIOD) {
        UartSoftTimer = HAL_GetTick();
        for (uint8_t i = 0; i < 3; i++) {
          motor_position[i] = get_motor_position(tripod[i]);
          serial_plotter_time = ((float)HAL_GetTick()) / 1000.0f;
          serial_plotter_size = sprintf(
              serial_plotter_str, "t:%.3f,pos_a:%.2f,pos_b:%.2f,pos_c:%.2f\r\n",
              serial_plotter_time,
              motor_position[TRIPOD_LEG_A_IDX] -
                  home_position[TRIPOD_LEG_A_IDX],
              motor_position[TRIPOD_LEG_B_IDX] -
                  home_position[TRIPOD_LEG_B_IDX],
              motor_position[TRIPOD_LEG_C_IDX] -
                  home_position[TRIPOD_LEG_C_IDX]);
          // https://sekigon-gonnoc.github.io/web-serial-plotter/
          HAL_UART_Transmit_DMA(huart2, serial_plotter_str,
                                serial_plotter_size);
          led_toggle_decimation++;
          led_toggle_decimation %= 50;
          if (led_toggle_decimation == 0) {
            HAL_GPIO_TogglePin(LD1_PORT, LD1_PIN);
          }
        }
      }

#elif defined(HAPTIC_TEST)

      motor_position[TRIPOD_LEG_B_IDX] =
          get_motor_position(TRIPOD_LEG_B_CAN_ID);
      if (fabs(fmod(motor_position[TRIPOD_LEG_B_IDX], DETENT_STEP)) <
          DETENT_WIDTH) {
        set_motor_position(
            TRIPOD_LEG_B_CAN_ID,
            motor_position[TRIPOD_LEG_B_IDX] -
                fmod(motor_position[TRIPOD_LEG_B_IDX], DETENT_STEP));
      }

#endif
    }
  }
} /* end main */
