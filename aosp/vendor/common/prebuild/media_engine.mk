CUR_PATH := vendor/common/prebuild

# CME
ifeq ($(CONFIG_ENABLE_CME),y)
PRODUCT_PACKAGES += \
  libCPHMediaEngine \
  libCPHHanboVideoEngine \
  libCPHMediaServer \
  libCaptureEngine \
  libVmiOperation \
  libVmiCJSON \
  libVmiMediaCommon \
  libEncodeEngine \
  libVmiDevice \
  libCPHVideoEngine \
  libRemoteEncoder \
  libd310encode \
  libdrm \
  libgbm \
  libopus \
  uInput \

PRODUCT_COPY_FILES += \
  $(CUR_PATH)/system/etc/mediaEngine/media_default.json:system/etc/mediaEngine/media_default.json \
  $(CUR_PATH)/system/bin/media_logrotate.sh:system/bin/media_logrotate.sh \
  $(CUR_PATH)/system/etc/init/media-engine.rc:system/etc/init/media-engine.rc \
  $(CUR_PATH)/system/usr/keylayout/Vendor_0001_Product_0001.kl:system/usr/keylayout/Vendor_0001_Product_0001.kl

endif

# audio hal
ifeq ($(CONFIG_ENABLE_HW_AUDIO),y)
PRODUCT_PACKAGES += \
  audio.primary.default \
  libopus.vendor 
endif