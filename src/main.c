#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/display.h>
#include <lvgl.h>
#include <zephyr/kernel.h>
#include <string.h>
#include "images.h"

#define LOG_LEVEL CONFIG_LOG_DEFAULT_LEVEL
#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(app);

int main(void)
{
    const struct device *display_dev;

    display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
    if (!device_is_ready(display_dev)) {
        LOG_ERR("Display device not ready");
        return 0;
    }

    lv_init();

    /* Make background white */
    lv_obj_clean(lv_scr_act());
    lv_obj_set_style_bg_color(lv_scr_act(), lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(lv_scr_act(), LV_OPA_COVER, 0);

    // Object creation and styling code
    lv_obj_t *image = lv_image_create(lv_scr_act());
    lv_img_set_src(image, &my_image);
    lv_obj_align(image, LV_ALIGN_CENTER, 0, 0);
    // lv_obj_set_style_image_opa(image, LV_OPA_COVER, 0);

    display_blanking_off(display_dev);

    lv_timer_handler();
    lv_refr_now(NULL);

    while (1) {
        k_sleep(K_FOREVER);
    }
}
