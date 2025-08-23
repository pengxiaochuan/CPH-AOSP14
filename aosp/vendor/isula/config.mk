
# product features rule
CONFIG_ROOT_MANAGER=y

ifeq ($(CONFIG_ROOT_MANAGER),y)
$(call soong_config_set,config,root_manager,true)
PRODUCT_PACKAGES += kauditd
endif
