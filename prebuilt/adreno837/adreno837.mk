# Adreno 837.0.9 userspace driver for the 642L; only used when the blobs are in lib/ and lib64/
ADRENO837_DIR := $(DEVICE_PATH)/prebuilt/adreno837
ADRENO837_LIBS := $(shell cd $(ADRENO837_DIR) 2>/dev/null && find lib lib64 -name '*.so' 2>/dev/null | sort)

ifneq ($(ADRENO837_LIBS),)
PRODUCT_COPY_FILES += $(foreach f,$(ADRENO837_LIBS),$(ADRENO837_DIR)/$(f):$(TARGET_COPY_OUT_VENDOR)/$(f))
endif
