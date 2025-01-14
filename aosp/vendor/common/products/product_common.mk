
PRODUCT_PACKAGES += \
	hwcomposer.kbox \
	hwcomposer.awmgpu \
	gralloc.kbox \
	Launcher3 \
	gps.kbox \
	sensors.kbox \
	camera.kbox \
	vinput \
	android.hardware.graphics.composer@2.1-impl \
	android.hardware.graphics.composer@2.1-service \
	android.hardware.graphics.mapper@2.0-impl-2.1 \
	android.hardware.graphics.allocator@2.0-impl \
	android.hardware.graphics.allocator@2.0-service \
	android.hardware.audio.service \
	android.hardware.audio@4.0-impl \
	android.hardware.audio.effect@4.0-impl \
	android.hardware.configstore@1.1 \
	android.hardware.configstore@1.1-service \
	android.hardware.gnss@1.0 \
	android.hardware.gnss@1.0-service \
	android.hardware.gnss@1.0-impl \
	android.hardware.sensors@1.0 \
	android.hardware.sensors@1.0-service \
	android.hardware.sensors@1.0-impl \
	android.hardware.camera.provider@2.4-impl \
    android.hardware.camera.provider@2.4-service_64 \
	android.hardware.radio@1.2-radio-service \
	libstagefrighthw \
	libmedia_omxcore \
	libmedia_omxvdec \
	media_codecs_kbox_video.xml \
	libVideoDecoder \
	rild \
	libreference-ril.kbox \
	libril \
    audio.primary.kbox \

PRODUCT_PROPERTY_OVERRIDES += \
	ro.hardware=kbox \
	ro.hardware.gralloc=kbox \
	ro.hardware.gps=kbox \
	ro.hardware.sensors=kbox \
	ro.hardware.camera=kbox \
	ro.hardware.hwcomposer=kbox \
	net.dns1=100.125.1.250 \
	net.address= \
	net.netmask= \
	ro.hardware.width=720 \
	ro.hardware.height=1280 \
    ro.hardware.fps=30 \
	ro.hardware.vulkan=radeon \
	ro.product.platform=radeon \
	ro.hardware.egl=mesa \
	ro.hardware.audio.primary=kbox \
	ro.hardware.gpurenderer=Mali_G76 \
	ro.hardware.omxsoftdecode=0 \
	qemu.hw.mainkeys=0 \
	qemu.sf.lcd_density=320 \
	sys.vmi.vk.texturecompress=1 \
	sys.vmi.gl.texturecompress=1 \
	exagear.debug=err \
	debug.sf.nobootanimation=1 \
	ro.boot.hardware=kbox \
	ro.com.android.media.swcodec.ion.heapmask=1 \
	debug.sf.vsync_reactor=false \
	ro.logd.kernel=false \
	rild.libpath=libreference-ril.kbox.so \
	ro.vmi.hardware.gpu=516 \
	ro.vmi.hardware.vpu=3

PRODUCT_COPY_FILES += \
	frameworks/native/data/etc/android.software.app_widgets.xml:system/etc/permissions/android.software.app_widgets.xml \
	frameworks/av/media/libstagefright/data/media_codecs_google_audio.xml:system/etc/media_codecs_google_audio.xml \
	frameworks/av/media/libstagefright/data/media_codecs_google_telephony.xml:system/etc/media_codecs_google_telephony.xml \
	frameworks/av/media/libstagefright/data/media_codecs_google_video.xml:system/etc/media_codecs_google_video.xml \
	frameworks/native/data/etc/android.hardware.vulkan.level-0.xml:system/etc/permissions/android.hardware.vulkan.level.xml \
	frameworks/native/data/etc/android.hardware.vulkan.version-1_0_3.xml:system/etc/permissions/android.hardware.vulkan.version.xml \
	frameworks/native/data/etc/android.software.backup.xml:system/etc/permissions/android.software.backup.xml \
	frameworks/native/data/etc/android.hardware.usb.accessory.xml:system/etc/permissions/android.hardware.usb.accessory.xml \
	vendor/common/android/etc/init.kbox.rc:root/init.kbox.rc \
	vendor/common/android/etc/handheld_core_hardware.xml:system/etc/permissions/handheld_core_hardware.xml \
	vendor/common/android/scripts/hook_cpuinfo.sh:root/hook_cpuinfo.sh \
	device/generic/goldfish/camera/media/profiles.xml:system/etc/media_profiles.xml \
	device/generic/goldfish/camera/media/codecs.xml:system/etc/media_codecs.xml \

# DEVICE_PACKAGE_OVERLAYS += \
#	vendor/common/products/overlay

PRODUCT_DEFAULT_DEV_CERTIFICATE := build/make/target/product/security/releasekey
