
# product features rule
CONFIG_ROOT_MANAGER=n

ifeq ($(CONFIG_ROOT_MANAGER),y)
$(call soong_config_set,config,root_manager,true)
PRODUCT_PACKAGES += kauditd
endif

CONFIG_ENABLE_CME=y
CONFIG_ENABLE_HW_AUDIO=y
CONFIG_ENABLE_HW_SENSOR=y