#include <stdio.h>
#include "ros_service_gpio_led.h"



void service_callback(const void *req, void *res)
{
    my_custom_interfaces__srv__ControlGpioLed_Request *req_in = (my_custom_interfaces__srv__ControlGpioLed_Request *)req;
    my_custom_interfaces__srv__ControlGpioLed_Response *res_in = (my_custom_interfaces__srv__ControlGpioLed_Response *)res;

    printf("Service request value: %d.\n", (int)req_in->gpio_state_goal);

    gpio_set_level(GPIO_NUM_18, (int)req_in->gpio_state_goal);

    rosidl_runtime_c__String response_error;
    response_error.data = "";
    response_error.capacity = 1024;
    response_error.size = 1024;

    res_in->success = true;
    res_in->error = response_error;
}

void micro_ros_task(void *arg)
{

    gpio_reset_pin(GPIO_NUM_18);
    gpio_set_direction(GPIO_NUM_18, GPIO_MODE_OUTPUT);
    gpio_set_level(GPIO_NUM_18, 0);

    rcl_allocator_t allocator = rcl_get_default_allocator();
    rclc_support_t support;

    // Create init_options.
    rcl_init_options_t init_options = rcl_get_zero_initialized_init_options();
    RCCHECK(rcl_init_options_init(&init_options, allocator));
    RCCHECK(rcl_init_options_set_domain_id(&init_options, DOMAIN_ID));

#ifdef CONFIG_MICRO_ROS_ESP_XRCE_DDS_MIDDLEWARE
    rmw_init_options_t *rmw_options = rcl_init_options_get_rmw_init_options(&init_options);

    // Static Agent IP and port can be used instead of autodisvery.
    RCCHECK(rmw_uros_options_set_udp_address(CONFIG_MICRO_ROS_AGENT_IP, CONFIG_MICRO_ROS_AGENT_PORT, rmw_options));
    // RCCHECK(rmw_uros_discover_agent(rmw_options));
#endif

    // Setup support structure.
    RCCHECK(rclc_support_init_with_options(&support, 0, NULL, &init_options, &allocator));

    // create node
    rcl_node_t node;
    RCCHECK(rclc_node_init_default(&node, "control_gpio_led", "", &support));

    // create service
    rcl_service_t service;
    RCCHECK(rclc_service_init_default(&service, &node, ROSIDL_GET_SRV_TYPE_SUPPORT(my_custom_interfaces, srv, ControlGpioLed), "/controlgpioled"));

    // create executor
    rclc_executor_t executor;
    RCCHECK(rclc_executor_init(&executor, &support.context, 1, &allocator));

    my_custom_interfaces__srv__ControlGpioLed_Response res;
    my_custom_interfaces__srv__ControlGpioLed_Request req;
    RCCHECK(rclc_executor_add_service(&executor, &service, &req, &res, service_callback));

    // Spin forever
    while (1)
    {
        rclc_executor_spin_some(&executor, RCL_MS_TO_NS(100));
        usleep(100000);
    }

    // Free resources
    RCCHECK(rcl_service_fini(&service, &node));
    RCCHECK(rcl_node_fini(&node));
}

void saludar()
{
    printf("hola mundo desde mi componente!\n");
}