#
# Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
# Description: makefile for customer lunch
#

$(call inherit-product, vendor/common/products/arm64/device.mk)
$(call inherit-product, vendor/common/products/common.mk)
$(call inherit-product, vendor/common/products/customer.mk)

PRODUCT_NAME := sayram_customer
PRODUCT_DEVICE := arm64
PRODUCT_BRAND := Huawei
PRODUCT_MODEL := cloudphone