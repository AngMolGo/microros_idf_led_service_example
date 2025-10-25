idf_component_register(SRCS "ros_service_gpio_led.c"
                    INCLUDE_DIRS "include"
                    REQUIRES "driver" "micro_ros_espidf_component")