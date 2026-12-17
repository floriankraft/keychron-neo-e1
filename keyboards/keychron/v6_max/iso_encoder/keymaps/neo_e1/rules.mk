VIA_ENABLE = no
SRC += neo_default_layer.c neo_state.c neo_output.c neo_integration.c

# Wireless defaults are defined after the board includes our config.h.
KEYMAP_H += $(KEYMAP_PATH)/indicators.h
