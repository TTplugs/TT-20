.RECIPEPREFIX := >

CXX ?= g++
CC ?= gcc
CXXFLAGS ?= -O3 -fPIC -std=c++17 -Wall -Wextra -fno-exceptions -fno-rtti -fno-stack-protector -fvisibility=hidden -Iinclude
LDFLAGS ?= -shared -Wl,--as-needed
LDLIBS ?= -lm

BUILD_DIR := build
SRC := src/TT20Plugin.cpp

PLUGINS := TT-20-Noise TT-20-Wobble TT-20-Distort TT-20-Digital TT-20-Space TT-20-Magnetic TT-200-Flux

PLUGIN_IDS_TT-20-Noise := 1
PLUGIN_IDS_TT-20-Wobble := 2
PLUGIN_IDS_TT-20-Distort := 3
PLUGIN_IDS_TT-20-Digital := 4
PLUGIN_IDS_TT-20-Space := 5
PLUGIN_IDS_TT-20-Magnetic := 6
PLUGIN_IDS_TT-200-Flux := 7

SO_TARGETS := $(foreach p,$(PLUGINS),$(p).lv2/$(p).so)

all: $(SO_TARGETS)

$(BUILD_DIR):
>mkdir -p $@

define PLUGIN_RULE
$(1).lv2/$(1).so: $(SRC) | $(BUILD_DIR)
>$(CXX) $(CXXFLAGS) -DTT20_PLUGIN=$$(PLUGIN_IDS_$(1)) -c $$< -o $(BUILD_DIR)/$(1).o
>$(CC) $(BUILD_DIR)/$(1).o -o $$@ $(LDFLAGS) $(LDLIBS)
endef

$(foreach p,$(PLUGINS),$(eval $(call PLUGIN_RULE,$(p))))

check: all
>for so in $(SO_TARGETS); do echo "== $$so =="; file "$$so"; nm -D "$$so" | grep lv2_descriptor || true; readelf -d "$$so" | grep NEEDED || true; strings -a "$$so" | grep -E 'GLIBC_|GLIBCXX_|GCC_' | sort -V | uniq || true; done
>if command -v lv2_validate >/dev/null 2>&1 && command -v sord_validate >/dev/null 2>&1; then for p in $(PLUGINS); do lv2_validate $$p.lv2/manifest.ttl $$p.lv2/$$p.ttl; done; else echo "lv2_validate or sord_validate not installed; skipping"; fi
>if command -v lv2lint >/dev/null 2>&1; then for p in $(PLUGINS); do uri=$$(grep -m1 '^<urn:' $$p.lv2/manifest.ttl | sed 's/[<>]//g'); LV2_PATH=. lv2lint -Mpack "$$uri"; done; else echo "lv2lint not installed; skipping"; fi

clean:
>rm -rf $(BUILD_DIR) $(SO_TARGETS)

.PHONY: all check clean

