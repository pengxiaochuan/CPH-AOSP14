CUR_PATH := vendor/common/prebuild
LIBRARY_FILE := system/core/rootdir/etc/public.libraries.android.txt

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
  Agentbin \
  androidexservice \
  pp \
  AppStore \
  Expansion \

PRODUCT_COPY_FILES += \
  $(CUR_PATH)/system/etc/mediaEngine/media_default.json:system/etc/mediaEngine/media_default.json \
  $(CUR_PATH)/system/bin/media_logrotate.sh:system/bin/media_logrotate.sh \
  $(CUR_PATH)/system/etc/init/media-engine.rc:system/etc/init/media-engine.rc \
  $(CUR_PATH)/system/usr/keylayout/Vendor_0001_Product_0001.kl:system/usr/keylayout/Vendor_0001_Product_0001.kl

$(shell grep -q "libCPHMediaEngine.so" $(LIBRARY_FILE) || echo "libCPHMediaEngine.so" >> $(LIBRARY_FILE))
else
$(shell sed -i '/libCPHMediaEngine.so/d' $(LIBRARY_FILE))
endif

# audio hal
ifeq ($(CONFIG_ENABLE_HW_AUDIO),y)
PRODUCT_PACKAGES += \
  audio.primary.default \
  libopus.vendor
endif

# sensor hal
ifeq ($(CONFIG_ENABLE_HW_SENSOR),y)
PRODUCT_PACKAGES += \
  sensors.default

PRODUCT_COPY_FILES += \
    $(CUR_PATH)/system/vendor/etc/sensor/sensor.db:system/vendor/etc/sensor/sensor.db
endif

# common
PRODUCT_COPY_FILES += \
    $(CUR_PATH)/system/bin/buildOverlayfs.sh:system/bin/buildOverlayfs.sh

PRODUCT_PACKAGES += \
    appctrl \
    libappctrl
