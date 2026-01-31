#include "servo_compensated_control.h"

#if defined(ARDUINO_ARCH_ESP32)
ledc_timer_config_t pwm_timers_config[LEDC_TIMER_MAX] = {
    {.timer_num = LEDC_TIMER_MAX},
    {.timer_num = LEDC_TIMER_MAX},
    {.timer_num = LEDC_TIMER_MAX},
    {.timer_num = LEDC_TIMER_MAX},
};
bool claimed_pwm_channels[LEDC_TIMER_MAX][LEDC_CHANNEL_MAX] = {};
uint8_t current_timer = LEDC_TIMER_0;
uint8_t current_timer_channel = LEDC_CHANNEL_0;

uint8_t servo_compensated::begin(pwm_val_t *_comp_array,
                                 calculate_duty_t calc_duty,
                                 gpio_num_t _pwm_pin)
{
  if (current_timer == LEDC_TIMER_MAX)
    return ESP_FAIL;

  // se o timer não estiver configurado, precisa configurá-lo
  if (pwm_timers_config[current_timer].timer_num == LEDC_TIMER_MAX)
  {
    pwm_timers_config[current_timer].speed_mode = LEDC_LOW_SPEED_MODE;
    pwm_timers_config[current_timer].duty_resolution = LEDC_TIMER_16_BIT;
    pwm_timers_config[current_timer].timer_num = static_cast<ledc_timer_t>(current_timer);
    pwm_timers_config[current_timer].freq_hz = 50;
    pwm_timers_config[current_timer].clk_cfg = LEDC_AUTO_CLK;
    ledc_timer_config(&pwm_timers_config[current_timer]);
  }

  pwm_pin = _pwm_pin;
  pwm_channel.gpio_num = pwm_pin;
  pwm_channel.speed_mode = LEDC_LOW_SPEED_MODE;
  pwm_channel.channel = static_cast<ledc_channel_t>(current_timer_channel);
  pwm_channel.timer_sel = static_cast<ledc_timer_t>(current_timer);
  pwm_channel.duty = 4500;
  pwm_channel.hpoint = 0;
  ledc_channel_config(&pwm_channel);

  Serial.printf("tim: %u, chan: %u\n", current_timer, current_timer_channel);
  claimed_pwm_channels[current_timer][current_timer_channel] = true;
  current_timer_channel++;
  if (current_timer_channel == LEDC_CHANNEL_MAX)
  {
    current_timer_channel = LEDC_CHANNEL_0;
    current_timer++;
  }

  if (_comp_array == NULL)
    return EINVAL;
  comp_array = _comp_array;

  calculate_duty = calc_duty;
  update_duty();
  return ESP_OK;
}
#endif

float servo_compensated::set_target_angle(float new_val)
{
  if (isnanf(new_val))
    return target_angle;
  if (new_val > max_angle)
    target_angle = max_angle;
  else if (new_val < min_angle)
    target_angle = min_angle;
  else
    target_angle = new_val;
  return target_angle;
}

float servo_compensated::get_target_angle() { return target_angle; }

float servo_compensated::set_cur_angle(float new_val)
{
  if (new_val > max_angle)
    cur_angle = max_angle;
  else if (new_val < min_angle)
    cur_angle = min_angle;
  else
    cur_angle = new_val;
  return cur_angle;
}

float servo_compensated::get_cur_angle() { return cur_angle; }

float servo_compensated::set_speed(float _max_step_per_ms)
{
  max_step_per_ms = _max_step_per_ms;
  return max_step_per_ms;
}

float servo_compensated::get_speed() { return max_step_per_ms; }

void servo_compensated::handle()
{
  uint32_t current_millis = millis();
  if (target_angle == cur_angle)
  {
    last_handle_time = current_millis;
    return;
  }
  float step = target_angle - cur_angle;
  float max_step_in_interval =
      (current_millis - last_handle_time) * max_step_per_ms;
  if (step > max_step_in_interval)
    step = max_step_in_interval;
  cur_angle += step;
  last_handle_time = current_millis;
  update_duty();
}

void servo_compensated::update_duty()
{
#if defined(ARDUINO_ARCH_ESP32)
  ledc_set_duty(pwm_channel.speed_mode, pwm_channel.channel,
                calculate_duty(this));
  ledc_update_duty(pwm_channel.speed_mode, pwm_channel.channel);
#endif
}