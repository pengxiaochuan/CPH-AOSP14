PRODUCT_PACKAGES := \
    hwcomposer.drm  \
    gralloc.kbox     \
    libGLES_mesa    \
    libtxc_dxtn     \
    libva \
    libva-drm \
    libva-android \
    radeonsi_drv_video

PRODUCT_PACKAGES += \
        libEGL_mesa \
        libGLESv1_CM_mesa \
        libGLESv2_mesa \
        libgallium_dri \
        libglapi

PRODUCT_PACKAGES += \
       vulkan.amd \
       libgbm \
       vulkan.radeon

PRODUCT_PROPERTY_OVERRIDES := \
    ro.hardware.vulkan.level = 1 \
    ro.opengles.version = 196610
