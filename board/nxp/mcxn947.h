typedef struct _port_config {
    uint16_t pull_select : 2;
    uint16_t pull_value : 1;
    uint16_t slew_rate : 1;
    uint16_t passive_filter_enable : 1;
    uint16_t open_drain_enable : 1;
    uint16_t drive_strength : 1;
    uint16_t : 1;
    uint16_t mux : 4;
    uint16_t input_buffer : 1;
    uint16_t invert_input : 1;
    uint16_t : 1;
    uint16_t lock_register : 1;
} port_config_t;