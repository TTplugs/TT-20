#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "lv2/core/lv2.h"

#define P_NOISE 1
#define P_WOBBLE 2
#define P_DISTORT 3
#define P_DIGITAL 4
#define P_SPACE 5
#define P_MAGNETIC 6
#define P_FLUX 7

#ifndef TT20_PLUGIN
#define TT20_PLUGIN P_NOISE
#endif

#if TT20_PLUGIN == P_NOISE
static const char* kUri = "urn:asier:lv2:tt20-noise";
enum { PARAM_COUNT = 7 };
static const float kMin[PARAM_COUNT] = {0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f};
static const float kMax[PARAM_COUNT] = {8.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
static const float kDef[PARAM_COUNT] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
static const uint8_t kInt[PARAM_COUNT] = {1, 0, 0, 0, 0, 1, 0};
#elif TT20_PLUGIN == P_WOBBLE
static const char* kUri = "urn:asier:lv2:tt20-wobble";
enum { PARAM_COUNT = 7 };
static const float kMin[PARAM_COUNT] = {0.0f, 0.1f, 6.0f, 0.0f, 0.0f, 0.0f, 0.0f};
static const float kMax[PARAM_COUNT] = {1.0f, 4.0f, 20.0f, 1.0f, 1.0f, 1.0f, 1.0f};
static const float kDef[PARAM_COUNT] = {0.5f, 0.8f, 10.0f, 0.0f, 0.0f, 1.0f, 0.0f};
static const uint8_t kInt[PARAM_COUNT] = {0, 0, 0, 0, 1, 0, 0};
#elif TT20_PLUGIN == P_DISTORT
static const char* kUri = "urn:asier:lv2:tt20-distort";
enum { PARAM_COUNT = 6 };
static const float kMin[PARAM_COUNT] = {0.0f, 0.0f, 20.0f, 20.0f, 0.0f, 0.0f};
static const float kMax[PARAM_COUNT] = {5.0f, 1.0f, 20000.0f, 20000.0f, 1.0f, 1.0f};
static const float kDef[PARAM_COUNT] = {0.0f, 0.0f, 200.0f, 8000.0f, 1.0f, 0.0f};
static const uint8_t kInt[PARAM_COUNT] = {1, 0, 0, 0, 0, 0};
#elif TT20_PLUGIN == P_DIGITAL
static const char* kUri = "urn:asier:lv2:tt20-digital";
enum { PARAM_COUNT = 8 };
static const float kMin[PARAM_COUNT] = {0.0f, 0.0f, 20.0f, 20.0f, 0.0f, 0.0f, 0.0f, 0.0f};
static const float kMax[PARAM_COUNT] = {1.0f, 1.0f, 20000.0f, 20000.0f, 1.0f, 1.0f, 1.0f, 1.0f};
static const float kDef[PARAM_COUNT] = {0.0f, 0.5f, 20.0f, 20000.0f, 0.0f, 0.0f, 1.0f, 0.0f};
static const uint8_t kInt[PARAM_COUNT] = {0, 0, 0, 0, 1, 0, 0, 0};
#elif TT20_PLUGIN == P_SPACE
static const char* kUri = "urn:asier:lv2:tt20-space";
enum { PARAM_COUNT = 7 };
static const float kMin[PARAM_COUNT] = {0.0f, 0.05f, 0.0f, 20.0f, 20.0f, 0.0f, 0.0f};
static const float kMax[PARAM_COUNT] = {1.0f, 8.0f, 100.0f, 20000.0f, 20000.0f, 1.0f, 1.0f};
static const float kDef[PARAM_COUNT] = {0.0f, 1.5f, 10.0f, 200.0f, 8000.0f, 0.0f, 0.0f};
static const uint8_t kInt[PARAM_COUNT] = {0, 0, 0, 0, 0, 1, 0};
#elif TT20_PLUGIN == P_MAGNETIC
static const char* kUri = "urn:asier:lv2:tt20-magnetic";
enum { PARAM_COUNT = 6 };
static const float kMin[PARAM_COUNT] = {0.0f, 0.0f, 6.0f, 0.0f, 0.0f, 0.0f};
static const float kMax[PARAM_COUNT] = {1.0f, 1.0f, 30.0f, 1.0f, 1.0f, 1.0f};
static const float kDef[PARAM_COUNT] = {0.0f, 0.5f, 12.0f, 0.0f, 0.0f, 0.0f};
static const uint8_t kInt[PARAM_COUNT] = {0, 0, 0, 0, 1, 0};
#else
static const char* kUri = "urn:asier:lv2:tt200-flux";
enum { PARAM_COUNT = 11 };
static const float kMin[PARAM_COUNT] = {0.0f, -18.0f, 0.0f, 20.0f, 0.0f, 2000.0f, 0.0f, -1.0f, 0.0f, -18.0f, 0.0f};
static const float kMax[PARAM_COUNT] = {1.0f, 18.0f, 1.0f, 2000.0f, 1.0f, 20000.0f, 1.0f, 1.0f, 1.0f, 18.0f, 2.0f};
static const float kDef[PARAM_COUNT] = {1.0f, 0.0f, 1.0f, 30.0f, 0.0f, 18000.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
static const uint8_t kInt[PARAM_COUNT] = {0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0};
#endif

enum { IN_L = 0, IN_R = 1, OUT_L = 2, OUT_R = 3, FIRST_CONTROL = 4 };
static constexpr float kPi = 3.14159265358979323846f;
static constexpr float kTwoPi = 6.28318530717958647692f;
static constexpr float kRefSampleRate = 48000.0f;

struct OnePole {
  float z;
};

struct Hp1 {
  float x1;
  float y1;
};

struct FluxState {
  float val;
  float target;
  uint32_t timer;
  uint32_t next;
};

#if TT20_PLUGIN == P_WOBBLE
static constexpr uint32_t kDelaySize = 32768u;
static constexpr uint32_t kDelayMask = kDelaySize - 1u;
#endif

#if TT20_PLUGIN == P_SPACE
static constexpr uint32_t kPdSize = 8192u;
static constexpr uint32_t kPdMask = kPdSize - 1u;
static constexpr uint32_t kCombSize = 4096u;
static constexpr uint32_t kCombMask = kCombSize - 1u;
static const float kNoteFreqs[12] = {220.0f, 233.082f, 246.942f, 261.626f, 277.183f, 293.665f,
                                     311.127f, 329.628f, 349.228f, 369.994f, 391.995f, 415.305f};
#endif

struct Plugin {
  float sr;
  const float* in_l;
  const float* in_r;
  float* out_l;
  float* out_r;
  const float* controls[PARAM_COUNT];
  float smooth[PARAM_COUNT];
  uint32_t rng;

#if TT20_PLUGIN == P_NOISE
  float pink[3], brown, hp_x, hp_y, hum_phase, am_phase;
  OnePole lp1, lp2;
  float env_follow, env_duck;
  FluxState flux;
  float click_env[8], click_amp[8];
#elif TT20_PLUGIN == P_WOBBLE
  float buf_l[kDelaySize] __attribute__((aligned(64)));
  float buf_r[kDelaySize] __attribute__((aligned(64)));
  uint32_t write;
  float wow_phase, flutter_phase1, flutter_phase2, flutter_phase3;
  float wow_rand, flutter_noise;
#elif TT20_PLUGIN == P_DISTORT
  OnePole lp_l, lp_r, hp_l, hp_r;
  float hp_x_l, hp_y_l, hp_x_r, hp_y_r;
  float transformer_l, transformer_r, fuzz_l, fuzz_r;
  FluxState flux;
#elif TT20_PLUGIN == P_DIGITAL
  OnePole lp_l, lp_r, hp_l, hp_r, smooth_l, smooth_r;
  float hp_x_l, hp_y_l, hp_x_r, hp_y_r;
  float held_l, held_r, phase;
  FluxState flux;
#elif TT20_PLUGIN == P_SPACE
  float pd_l[kPdSize] __attribute__((aligned(64)));
  float pd_r[kPdSize] __attribute__((aligned(64)));
  uint32_t pd_pos;
  float comb_l[12][kCombSize] __attribute__((aligned(64)));
  float comb_r[12][kCombSize] __attribute__((aligned(64)));
  OnePole damp_lp_l[12], damp_lp_r[12];
  Hp1 damp_hp_l[12], damp_hp_r[12];
  uint32_t comb_pos[12];
  float flux_phase;
#elif TT20_PLUGIN == P_MAGNETIC
  float wear_l, wear_r, wear_target_l, wear_target_r;
  uint32_t wear_timer_l, wear_timer_r, wear_next_l, wear_next_r;
  float flutter_phase_l, flutter_phase_r, flutter_noise_l, flutter_noise_r;
  int drop_active_l, drop_active_r;
  uint32_t drop_pos_l, drop_pos_r, drop_len_l, drop_len_r, drop_next_l, drop_next_r, drop_timer_l, drop_timer_r;
#else
  OnePole lp_l, lp_r, tone_l, tone_r, mid_l, mid_r;
  Hp1 hp_l1, hp_l2, hp_r1, hp_r2;
  float gain_in, gain_out, width_s;
#endif
};

static bool finite_float(float x) { return __builtin_isfinite(x); }
static bool finite_double(double x) { return __builtin_isfinite(x); }
static float finite_or(float x, float fallback) { return finite_float(x) ? x : fallback; }
static float clampf(float x, float lo, float hi) {
  x = finite_or(x, lo);
  return x < lo ? lo : (x > hi ? hi : x);
}
static float zap(float x) {
  x = finite_or(x, 0.0f);
  return fabsf(x) < 1.0e-20f ? 0.0f : x;
}
static float sample_rate(const Plugin* p) {
  return (p && finite_float(p->sr) && p->sr >= 1000.0f && p->sr <= 384000.0f) ? p->sr : kRefSampleRate;
}
static int nearest_int(float x) {
  x = finite_or(x, 0.0f);
  return static_cast<int>(x + (x >= 0.0f ? 0.5f : -0.5f));
}
static float quantize_2(float x) {
  const float scaled = finite_or(x, 0.0f) * 100.0f;
  const int32_t rounded = static_cast<int32_t>(scaled + (scaled >= 0.0f ? 0.5f : -0.5f));
  return static_cast<float>(rounded) * 0.01f;
}
static __attribute__((unused)) float wrap01(float x) {
  if (!finite_float(x)) return 0.0f;
  while (x >= 1.0f) x -= 1.0f;
  while (x < 0.0f) x += 1.0f;
  return x;
}
static __attribute__((unused)) float db_to_gain(float db) { return finite_or(powf(10.0f, db * 0.05f), 1.0f); }
static float onepole_alpha(float fc, float sr) {
  fc = clampf(fc, 2.0f, sr * 0.45f);
  return clampf(1.0f - expf(-kTwoPi * fc / sr), 0.00001f, 0.99f);
}
static uint32_t next_u32(uint32_t* s) {
  *s ^= *s << 13;
  *s ^= *s >> 17;
  *s ^= *s << 5;
  return *s;
}
static float rand_uni(uint32_t* s) {
  return static_cast<float>((next_u32(s) >> 8) & 0x00FFFFFFu) * (1.0f / 16777215.0f);
}
static float rand_bi(uint32_t* s) { return rand_uni(s) * 2.0f - 1.0f; }
static float fast_tanh(float x) {
  x = clampf(x, -3.0f, 3.0f);
  const float x2 = x * x;
  return finite_or(x * (27.0f + x2) / (27.0f + 9.0f * x2), 0.0f);
}
static float soft_limit(float x) { return fast_tanh(x * 1.12f); }
static __attribute__((unused)) float lp_tick(OnePole* p, float x, float fc, float sr) {
  p->z += (x - p->z) * onepole_alpha(fc, sr);
  p->z = zap(p->z);
  return p->z;
}
static __attribute__((unused)) float hp_tick(float* x1, float* y1, float x, float fc, float sr) {
  const float r = clampf(expf(-kTwoPi * clampf(fc, 2.0f, sr * 0.45f) / sr), 0.00001f, 0.9999f);
  const float y = r * ((*y1) + x - (*x1));
  *x1 = x;
  *y1 = zap(y);
  return *y1;
}
static __attribute__((unused)) void update_flux(Plugin* p, FluxState* f, float amount, float min_sec, float max_sec) {
  if (amount <= 1.0e-5f) {
    f->val += (1.0f - f->val) * 0.001f;
    return;
  }
  f->timer += 1u;
  if (f->timer >= f->next) {
    const float sr = sample_rate(p);
    const float seconds = min_sec + rand_uni(&p->rng) * (max_sec - min_sec);
    f->next = static_cast<uint32_t>(seconds * sr);
    if (f->next < 1u) f->next = 1u;
    f->timer = 0u;
    f->target = 1.0f + (rand_bi(&p->rng) * amount * 0.30f);
  }
  f->val += (f->target - f->val) * 0.001f;
}

#if TT20_PLUGIN == P_WOBBLE
static float read_delay(const float* buf, uint32_t wpos, float delay) {
  delay = clampf(delay, 2.0f, static_cast<float>(kDelaySize - 3u));
  float r = static_cast<float>(wpos) - delay;
  while (r < 0.0f) r += static_cast<float>(kDelaySize);
  const int32_t i = static_cast<int32_t>(r);
  const float t = r - static_cast<float>(i);
  const float x0 = buf[static_cast<uint32_t>(i - 1) & kDelayMask];
  const float x1 = buf[static_cast<uint32_t>(i) & kDelayMask];
  const float x2 = buf[static_cast<uint32_t>(i + 1) & kDelayMask];
  const float x3 = buf[static_cast<uint32_t>(i + 2) & kDelayMask];
  const float a = -0.5f * x0 + 1.5f * x1 - 1.5f * x2 + 0.5f * x3;
  const float b = x0 - 2.5f * x1 + 2.0f * x2 - 0.5f * x3;
  const float c = -0.5f * x0 + 0.5f * x2;
  return finite_or(((a * t + b) * t + c) * t + x1, 0.0f);
}
#endif

static void process_plugin(Plugin* p, float dry_l, float dry_r, float* out_l, float* out_r) {
  const float sr = sample_rate(p);

#if TT20_PLUGIN == P_NOISE
  const int type = nearest_int(p->smooth[0]);
  const float vol = p->smooth[1];
  const float tone = p->smooth[2];
  const float follow = p->smooth[3];
  const float duck = p->smooth[4];
  const float flux = p->smooth[6];
  const float env_in = fabsf(dry_l) > fabsf(dry_r) ? fabsf(dry_l) : fabsf(dry_r);
  p->env_follow += (env_in - p->env_follow) * onepole_alpha(12.0f, sr);
  p->env_duck += (env_in - p->env_duck) * onepole_alpha(25.0f, sr);
  update_flux(p, &p->flux, flux, 5.0f, 30.0f);

  float w = rand_bi(&p->rng);
  p->pink[0] = 0.99886f * p->pink[0] + w * 0.0555179f;
  p->pink[1] = 0.99332f * p->pink[1] + w * 0.0750759f;
  p->pink[2] = 0.96900f * p->pink[2] + w * 0.1538520f;
  float pink = (p->pink[0] + p->pink[1] + p->pink[2] + w * 0.5362f) * 0.11f;
  p->brown = clampf(p->brown + w * 0.015f, -1.0f, 1.0f);
  p->hum_phase = wrap01(p->hum_phase + 60.0f / sr);
  p->am_phase = wrap01(p->am_phase + 0.65f / sr);

  float n = pink;
  if (type == 0) {
    n = pink * 0.35f;
    if (rand_uni(&p->rng) < vol * 0.00008f) {
      for (int i = 0; i < 8; ++i) {
        if (p->click_env[i] <= 1.0e-5f) {
          p->click_env[i] = 1.0f;
          p->click_amp[i] = (0.05f + rand_uni(&p->rng) * 0.25f) * (rand_uni(&p->rng) > 0.5f ? 1.0f : -1.0f);
          break;
        }
      }
    }
    for (int i = 0; i < 8; ++i) {
      n += p->click_amp[i] * p->click_env[i];
      p->click_env[i] *= 0.92f;
    }
  } else if (type == 1) {
    n = lp_tick(&p->lp1, pink, 8000.0f, sr);
  } else if (type == 2) {
    n = lp_tick(&p->lp1, pink * 0.55f + w * 0.45f, 12000.0f, sr);
  } else if (type == 3) {
    float bp = hp_tick(&p->hp_x, &p->hp_y, lp_tick(&p->lp1, w, 6500.0f, sr), 900.0f, sr);
    n = bp * (1.0f + 0.25f * sinf(kTwoPi * p->am_phase));
  } else if (type == 4) {
    n = p->brown * 0.7f + pink * 0.3f;
  } else if (type == 5) {
    n = sinf(kTwoPi * p->hum_phase) * 0.55f + sinf(kTwoPi * wrap01(p->hum_phase * 2.0f)) * 0.20f + pink * 0.15f;
  } else if (type == 6) {
    n = hp_tick(&p->hp_x, &p->hp_y, w, 2000.0f, sr);
  } else if (type == 7) {
    n = fast_tanh((w * 0.6f + pink * 0.4f) * 2.5f);
  } else {
    n = lp_tick(&p->lp1, w, 200.0f, sr);
  }
  const float low_g = 1.0f + (tone < 0.0f ? -tone : 0.0f) * 2.5f;
  const float high_g = 1.0f + (tone > 0.0f ? tone : 0.0f) * 2.5f;
  const float low = lp_tick(&p->lp2, n, 1200.0f, sr);
  n = low * low_g + (n - low) * high_g;
  const float follow_gain = (1.0f - follow) + follow * clampf(p->env_follow * 3.0f, 0.0f, 1.4f);
  const float duck_gain = 1.0f - duck * clampf(p->env_duck * 2.0f, 0.0f, 0.85f);
  n *= vol * p->flux.val * follow_gain * duck_gain * 0.45f;
  *out_l = dry_l + n;
  *out_r = dry_r + n;

#elif TT20_PLUGIN == P_WOBBLE
  const float bal = p->smooth[0], wow_rate = p->smooth[1], flutter_rate = p->smooth[2];
  const float depth = p->smooth[3], stereo = p->smooth[4], mix = p->smooth[5], flux = p->smooth[6];
  p->buf_l[p->write] = dry_l;
  p->buf_r[p->write] = dry_r;
  p->wow_phase = wrap01(p->wow_phase + wow_rate * (1.0f + p->wow_rand * flux * 0.15f) / sr);
  p->flutter_phase1 = wrap01(p->flutter_phase1 + flutter_rate / sr);
  p->flutter_phase2 = wrap01(p->flutter_phase2 + flutter_rate * 2.0f / sr);
  p->flutter_phase3 = wrap01(p->flutter_phase3 + flutter_rate * 3.0f / sr);
  p->wow_rand += (rand_bi(&p->rng) - p->wow_rand) * onepole_alpha(0.5f, sr);
  p->flutter_noise += (rand_bi(&p->rng) - p->flutter_noise) * onepole_alpha(flutter_rate * 0.5f, sr);
  const float wow_lfo = sinf(kTwoPi * p->wow_phase) * (1.0f - flux) + p->wow_rand * flux;
  const float fl_lfo = (sinf(kTwoPi * p->flutter_phase1) + sinf(kTwoPi * wrap01(p->flutter_phase2 + 0.05f)) * 0.3f + sinf(kTwoPi * wrap01(p->flutter_phase3 + 0.13f)) * 0.1f) * (1.0f - flux) + p->flutter_noise * flux;
  const float wow_d = sr * 0.029f * depth * (1.0f - bal);
  const float fl_d = sr * 0.007f * depth * bal;
  const float base = 24.0f + wow_d + fl_d;
  const float mod_l = stereo >= 0.5f ? wow_lfo * wow_d : (wow_lfo * wow_d + fl_lfo * fl_d);
  const float mod_r = stereo >= 0.5f ? fl_lfo * fl_d : (wow_lfo * wow_d + fl_lfo * fl_d);
  const float wet_l = read_delay(p->buf_l, p->write, base + mod_l);
  const float wet_r = read_delay(p->buf_r, p->write, base + mod_r);
  p->write = (p->write + 1u) & kDelayMask;
  *out_l = dry_l * (1.0f - mix) + wet_l * mix;
  *out_r = dry_r * (1.0f - mix) + wet_r * mix;

#elif TT20_PLUGIN == P_DISTORT
  const int type = nearest_int(p->smooth[0]);
  const float amount = p->smooth[1], focus_lo = p->smooth[2], focus_hi = p->smooth[3], mix = p->smooth[4], flux = p->smooth[5];
  update_flux(p, &p->flux, flux, 0.5f, 3.0f);
  const float drive = clampf(amount * p->flux.val, 0.0f, 1.0f);
  float low_l = lp_tick(&p->lp_l, dry_l, focus_hi, sr);
  float low_r = lp_tick(&p->lp_r, dry_r, focus_hi, sr);
  float band_l = hp_tick(&p->hp_x_l, &p->hp_y_l, low_l, focus_lo, sr);
  float band_r = hp_tick(&p->hp_x_r, &p->hp_y_r, low_r, focus_lo, sr);
  float rest_l = dry_l - band_l;
  float rest_r = dry_r - band_r;
  const float g = 1.0f + drive * drive * 24.0f;
  float dl = band_l * g, dr = band_r * g;
  if (type == 0) {
    dl = dl >= 0.0f ? dl / (1.0f + fabsf(dl)) : dl / (1.0f + 0.72f * fabsf(dl));
    dr = dr >= 0.0f ? dr / (1.0f + fabsf(dr)) : dr / (1.0f + 0.72f * fabsf(dr));
  } else if (type == 1) {
    p->transformer_l = 0.7f * dl + 0.3f * p->transformer_l;
    p->transformer_r = 0.7f * dr + 0.3f * p->transformer_r;
    dl = fast_tanh(p->transformer_l * 0.85f);
    dr = fast_tanh(p->transformer_r * 0.85f);
  } else if (type == 2) {
    dl = fast_tanh((dl > 0.0f ? dl : dl * 0.18f) * 1.8f);
    dr = fast_tanh((dr > 0.0f ? dr : dr * 0.18f) * 1.8f);
  } else if (type == 3) {
    dl = fast_tanh(dl);
    dr = fast_tanh(dr);
  } else if (type == 4) {
    dl = fabsf(dl + 1.0f) - fabsf(dl - 1.0f) - dl;
    dr = fabsf(dr + 1.0f) - fabsf(dr - 1.0f) - dr;
  } else {
    p->fuzz_l += (fast_tanh(dl * 2.5f) - p->fuzz_l) * 0.25f;
    p->fuzz_r += (fast_tanh(dr * 2.5f) - p->fuzz_r) * 0.25f;
    dl = p->fuzz_l;
    dr = p->fuzz_r;
  }
  const float agc = 1.0f / (1.0f + drive * 0.9f);
  const float wet_l = rest_l + dl * agc;
  const float wet_r = rest_r + dr * agc;
  *out_l = dry_l * (1.0f - mix) + wet_l * mix;
  *out_r = dry_r * (1.0f - mix) + wet_r * mix;

#elif TT20_PLUGIN == P_DIGITAL
  const float amount = p->smooth[0], bal = p->smooth[1], focus_lo = p->smooth[2], focus_hi = p->smooth[3];
  const int cut = nearest_int(p->smooth[4]);
  const float smooth = p->smooth[5], mix = p->smooth[6], flux = p->smooth[7];
  update_flux(p, &p->flux, flux, 1.0f, 4.0f);
  const float eff = clampf(amount * p->flux.val, 0.0f, 1.0f);
  float low_l = lp_tick(&p->lp_l, dry_l, focus_hi, sr);
  float low_r = lp_tick(&p->lp_r, dry_r, focus_hi, sr);
  float band_l = hp_tick(&p->hp_x_l, &p->hp_y_l, low_l, focus_lo, sr);
  float band_r = hp_tick(&p->hp_x_r, &p->hp_y_r, low_r, focus_lo, sr);
  float rest_l = cut ? 0.0f : dry_l - band_l;
  float rest_r = cut ? 0.0f : dry_r - band_r;
  const float srr_amt = eff * (1.0f - bal);
  const float bits_amt = eff * bal;
  const float target_sr = sr * powf(4000.0f / sr, srr_amt);
  p->phase += target_sr / sr;
  if (p->phase >= 1.0f) {
    p->phase -= 1.0f;
    p->held_l = band_l;
    p->held_r = band_r;
  }
  float ql = p->held_l, qr = p->held_r;
  int bits = 24 - nearest_int(bits_amt * 23.0f);
  if (bits < 1) bits = 1;
  if (bits > 24) bits = 24;
  const float steps = static_cast<float>(1u << static_cast<uint32_t>(bits));
  ql = floorf(ql * steps * 0.5f + 0.5f) / (steps * 0.5f);
  qr = floorf(qr * steps * 0.5f + 0.5f) / (steps * 0.5f);
  if (smooth > 1.0e-5f) {
    const float fc = 18000.0f * powf(1200.0f / 18000.0f, smooth);
    ql = lp_tick(&p->smooth_l, ql, fc, sr);
    qr = lp_tick(&p->smooth_r, qr, fc, sr);
  }
  const float wet_l = rest_l + ql;
  const float wet_r = rest_r + qr;
  *out_l = dry_l * (1.0f - mix) + wet_l * mix;
  *out_r = dry_r * (1.0f - mix) + wet_r * mix;

#elif TT20_PLUGIN == P_SPACE
  const float amount = p->smooth[0], decay = p->smooth[1], predelay = p->smooth[2];
  const float focus_lo = p->smooth[3], focus_hi = p->smooth[4], stereo = p->smooth[5], flux = p->smooth[6];
  const uint32_t pd = static_cast<uint32_t>(clampf(predelay * sr * 0.001f, 0.0f, static_cast<float>(kPdSize - 1u)));
  p->pd_l[p->pd_pos] = dry_l;
  p->pd_r[p->pd_pos] = dry_r;
  const uint32_t pd_read = (p->pd_pos + kPdSize - pd) & kPdMask;
  p->pd_pos = (p->pd_pos + 1u) & kPdMask;
  const float in_l = p->pd_l[pd_read];
  const float in_r = p->pd_r[pd_read];
  p->flux_phase = wrap01(p->flux_phase + (0.08f + flux * 0.32f) / sr);
  float wet_l = 0.0f, wet_r = 0.0f;
  for (uint32_t c = 0; c < 12u; ++c) {
    const float det = 1.0f + flux * 0.004f * sinf(kTwoPi * wrap01(p->flux_phase + static_cast<float>(c) * 0.071f));
    uint32_t dl = static_cast<uint32_t>(clampf(sr / (kNoteFreqs[c] * det), 1.0f, static_cast<float>(kCombSize - 1u)));
    uint32_t dr = static_cast<uint32_t>(clampf(sr / (kNoteFreqs[c] * (stereo >= 0.5f ? 1.005f : 1.0f) * det), 1.0f, static_cast<float>(kCombSize - 1u)));
    const uint32_t rp_l = (p->comb_pos[c] + kCombSize - dl) & kCombMask;
    const uint32_t rp_r = (p->comb_pos[c] + kCombSize - dr) & kCombMask;
    float d_l = p->comb_l[c][rp_l];
    float d_r = p->comb_r[c][rp_r];
    d_l = hp_tick(&p->damp_hp_l[c].x1, &p->damp_hp_l[c].y1, lp_tick(&p->damp_lp_l[c], d_l, focus_hi, sr), focus_lo, sr);
    d_r = hp_tick(&p->damp_hp_r[c].x1, &p->damp_hp_r[c].y1, lp_tick(&p->damp_lp_r[c], d_r, focus_hi, sr), focus_lo, sr);
    const float delay_t_l = static_cast<float>(dl) / sr;
    const float fb = clampf(powf(10.0f, -3.0f * delay_t_l / clampf(decay, 0.05f, 8.0f)), 0.0f, 0.985f);
    const float mono_in = (in_l + in_r) * 0.5f;
    p->comb_l[c][p->comb_pos[c]] = (stereo >= 0.5f ? in_l : mono_in) + d_l * fb;
    p->comb_r[c][p->comb_pos[c]] = (stereo >= 0.5f ? in_r : mono_in) + d_r * fb;
    wet_l += d_l;
    wet_r += (stereo >= 0.5f ? d_r : d_l);
    p->comb_pos[c] = (p->comb_pos[c] + 1u) & kCombMask;
  }
  wet_l *= 1.0f / 12.0f;
  wet_r *= 1.0f / 12.0f;
  *out_l = dry_l + wet_l * amount;
  *out_r = dry_r + wet_r * amount;

#elif TT20_PLUGIN == P_MAGNETIC
  const float amount = p->smooth[0], bal = p->smooth[1], rate = p->smooth[2], drops = p->smooth[3];
  const int stereo = nearest_int(p->smooth[4]);
  const float flux = p->smooth[5];
  const float wear_amt = amount * (1.0f - bal);
  const float fl_amt = amount * bal;
  const uint32_t min_next = static_cast<uint32_t>(0.5f * sr);
  const uint32_t rand_next = static_cast<uint32_t>(4.5f * sr);
  if (++p->wear_timer_l >= p->wear_next_l) {
    p->wear_next_l = min_next + (next_u32(&p->rng) % (rand_next + 1u));
    p->wear_timer_l = 0u;
    p->wear_target_l = 1.0f - rand_uni(&p->rng) * wear_amt * 0.40f;
  }
  if (++p->wear_timer_r >= p->wear_next_r) {
    p->wear_next_r = min_next + (next_u32(&p->rng) % (rand_next + 1u));
    p->wear_timer_r = 0u;
    p->wear_target_r = 1.0f - rand_uni(&p->rng) * wear_amt * 0.40f;
  }
  p->wear_l += (p->wear_target_l - p->wear_l) * onepole_alpha(0.35f, sr);
  p->wear_r += (p->wear_target_r - p->wear_r) * onepole_alpha(0.35f, sr);
  p->flutter_phase_l = wrap01(p->flutter_phase_l + rate / sr);
  p->flutter_phase_r = wrap01(p->flutter_phase_r + (rate * 1.03f) / sr);
  p->flutter_noise_l += (rand_bi(&p->rng) - p->flutter_noise_l) * onepole_alpha(rate * 0.3f, sr);
  p->flutter_noise_r += (rand_bi(&p->rng) - p->flutter_noise_r) * onepole_alpha(rate * 0.31f, sr);
  const float lfo_l = (sinf(kTwoPi * p->flutter_phase_l) * 0.7f + sinf(kTwoPi * wrap01(p->flutter_phase_l * 1.7f + 0.08f)) * 0.3f) * (1.0f - flux) + p->flutter_noise_l * flux;
  const float lfo_r = (sinf(kTwoPi * p->flutter_phase_r) * 0.7f + sinf(kTwoPi * wrap01(p->flutter_phase_r * 1.7f + 0.11f)) * 0.3f) * (1.0f - flux) + p->flutter_noise_r * flux;
  float gain_l = p->wear_l * (1.0f - fl_amt * 0.45f * (lfo_l * 0.5f + 0.5f));
  float gain_r = (stereo ? p->wear_r : p->wear_l) * (1.0f - fl_amt * 0.45f * ((stereo ? lfo_r : lfo_l) * 0.5f + 0.5f));
  auto dropout = [&](int* active, uint32_t* pos, uint32_t* len, uint32_t* next, uint32_t* timer) -> float {
    if (drops < 0.001f) return 1.0f;
    if (!*active && ++(*timer) >= *next) {
      *active = 1;
      *timer = 0u;
      *pos = 0u;
      *len = static_cast<uint32_t>((0.005f + rand_uni(&p->rng) * 0.095f) * sr);
      *next = static_cast<uint32_t>((0.5f + (1.0f - drops) * 4.5f) * sr);
    }
    if (!*active) return 1.0f;
    const float t = static_cast<float>(*pos) / static_cast<float>(*len ? *len : 1u);
    float env = 1.0f;
    const float floor_v = 0.05f + (1.0f - drops) * 0.5f;
    if (t < 0.15f) env = 1.0f - (t / 0.15f) * (1.0f - floor_v);
    else if (t < 0.7f) env = floor_v;
    else env = floor_v + ((t - 0.7f) / 0.3f) * (1.0f - floor_v);
    *pos += 1u;
    if (*pos >= *len) *active = 0;
    return clampf(env, 0.0f, 1.0f);
  };
  const float drop_l = dropout(&p->drop_active_l, &p->drop_pos_l, &p->drop_len_l, &p->drop_next_l, &p->drop_timer_l);
  const float drop_r = stereo ? dropout(&p->drop_active_r, &p->drop_pos_r, &p->drop_len_r, &p->drop_next_r, &p->drop_timer_r) : drop_l;
  gain_l *= drop_l;
  gain_r *= drop_r;
  *out_l = dry_l * gain_l;
  *out_r = dry_r * gain_r;

#else
  const float magnitude = p->smooth[0];
  const float in_gain = p->smooth[1] * magnitude;
  const int eq_on = nearest_int(p->smooth[2]);
  const float hp = p->smooth[3], hp_hard = p->smooth[4], lp = p->smooth[5], lp_hard = p->smooth[6];
  const float tone = p->smooth[7] * magnitude;
  const int tone_mode = nearest_int(p->smooth[8]);
  const float out_gain = p->smooth[9] * magnitude;
  const float width = p->smooth[10];
  p->gain_in += (db_to_gain(in_gain) - p->gain_in) * onepole_alpha(10.0f, sr);
  p->gain_out += (db_to_gain(out_gain) - p->gain_out) * onepole_alpha(10.0f, sr);
  p->width_s += (width - p->width_s) * onepole_alpha(10.0f, sr);
  float l = dry_l * p->gain_in;
  float r = dry_r * p->gain_in;
  if (eq_on) {
    l = hp_tick(&p->hp_l1.x1, &p->hp_l1.y1, l, hp, sr);
    r = hp_tick(&p->hp_r1.x1, &p->hp_r1.y1, r, hp, sr);
    if (hp_hard >= 0.5f) {
      l = hp_tick(&p->hp_l2.x1, &p->hp_l2.y1, l, hp, sr);
      r = hp_tick(&p->hp_r2.x1, &p->hp_r2.y1, r, hp, sr);
    }
    l = lp_tick(&p->lp_l, l, lp, sr);
    r = lp_tick(&p->lp_r, r, lp, sr);
    if (lp_hard >= 0.5f) {
      l = lp_tick(&p->mid_l, l, lp, sr);
      r = lp_tick(&p->mid_r, r, lp, sr);
    }
    if (tone_mode == 0) {
      const float low_l = lp_tick(&p->tone_l, l, 1000.0f, sr);
      const float low_r = lp_tick(&p->tone_r, r, 1000.0f, sr);
      const float low_g = db_to_gain(-tone * 8.0f);
      const float hi_g = db_to_gain(tone * 8.0f);
      l = low_l * low_g + (l - low_l) * hi_g;
      r = low_r * low_g + (r - low_r) * hi_g;
    } else {
      const float mid_l = lp_tick(&p->tone_l, hp_tick(&p->hp_l2.x1, &p->hp_l2.y1, l, 350.0f, sr), 3500.0f, sr);
      const float mid_r = lp_tick(&p->tone_r, hp_tick(&p->hp_r2.x1, &p->hp_r2.y1, r, 350.0f, sr), 3500.0f, sr);
      const float mg = db_to_gain(tone * 12.0f) - 1.0f;
      l += mid_l * mg;
      r += mid_r * mg;
    }
  }
  const float mid = (l + r) * 0.5f;
  const float side = (l - r) * 0.5f;
  const float side_gain = p->width_s <= 1.0f ? p->width_s : 1.0f;
  const float mid_gain = p->width_s <= 1.0f ? 1.0f : 1.0f - (p->width_s - 1.0f);
  *out_l = (mid * mid_gain + side * side_gain) * p->gain_out;
  *out_r = (mid * mid_gain - side * side_gain) * p->gain_out;
#endif
}

static void reset_dsp(Plugin* p) {
  if (!p) return;
  const float sr = sample_rate(p);
  const float* in_l = p->in_l;
  const float* in_r = p->in_r;
  float* out_l = p->out_l;
  float* out_r = p->out_r;
  const float* controls[PARAM_COUNT];
  for (uint32_t i = 0; i < PARAM_COUNT; ++i) controls[i] = p->controls[i];
  memset(p, 0, sizeof(Plugin));
  p->sr = sr;
  p->in_l = in_l;
  p->in_r = in_r;
  p->out_l = out_l;
  p->out_r = out_r;
  for (uint32_t i = 0; i < PARAM_COUNT; ++i) {
    p->controls[i] = controls[i];
    p->smooth[i] = kDef[i];
  }
  p->rng = 0x54543230u + static_cast<uint32_t>(TT20_PLUGIN) * 0x1020304u;
#if TT20_PLUGIN == P_NOISE || TT20_PLUGIN == P_DISTORT || TT20_PLUGIN == P_DIGITAL
  p->flux.val = 1.0f;
  p->flux.target = 1.0f;
  p->flux.next = 1u;
#endif
#if TT20_PLUGIN == P_MAGNETIC
  p->wear_l = p->wear_r = p->wear_target_l = p->wear_target_r = 1.0f;
  p->wear_next_l = p->wear_next_r = static_cast<uint32_t>(sample_rate(p));
  p->drop_next_l = p->drop_next_r = static_cast<uint32_t>(sample_rate(p));
#endif
#if TT20_PLUGIN == P_FLUX
  p->gain_in = p->gain_out = p->width_s = 1.0f;
#endif
}

static LV2_Handle instantiate(const LV2_Descriptor*, double rate, const char*, const LV2_Feature* const*) {
  Plugin* p = static_cast<Plugin*>(malloc(sizeof(Plugin)));
  if (!p) return nullptr;
  memset(p, 0, sizeof(Plugin));
  p->sr = (finite_double(rate) && rate >= 1000.0 && rate <= 384000.0) ? static_cast<float>(rate) : kRefSampleRate;
  for (uint32_t i = 0; i < PARAM_COUNT; ++i) p->smooth[i] = kDef[i];
  reset_dsp(p);
  return p;
}

static void connect_port(LV2_Handle instance, uint32_t port, void* data) {
  Plugin* p = static_cast<Plugin*>(instance);
  if (!p) return;
  if (port == IN_L) p->in_l = static_cast<const float*>(data);
  else if (port == IN_R) p->in_r = static_cast<const float*>(data);
  else if (port == OUT_L) p->out_l = static_cast<float*>(data);
  else if (port == OUT_R) p->out_r = static_cast<float*>(data);
  else if (port >= FIRST_CONTROL && port < FIRST_CONTROL + PARAM_COUNT) p->controls[port - FIRST_CONTROL] = static_cast<const float*>(data);
}

static void activate(LV2_Handle instance) { reset_dsp(static_cast<Plugin*>(instance)); }

static void run(LV2_Handle instance, uint32_t nframes) {
  Plugin* p = static_cast<Plugin*>(instance);
  if (!p || !p->out_l || !p->out_r) return;
  const float sr = sample_rate(p);
  const float step = 1.0f - expf(-1.0f / (sr * 0.012f));
  for (uint32_t i = 0; i < nframes; ++i) {
    for (uint32_t k = 0; k < PARAM_COUNT; ++k) {
      float target = p->controls[k] ? *p->controls[k] : kDef[k];
      target = clampf(target, kMin[k], kMax[k]);
      if (kInt[k]) p->smooth[k] = clampf(static_cast<float>(nearest_int(target)), kMin[k], kMax[k]);
      else {
        target = quantize_2(target);
        p->smooth[k] = zap(clampf(p->smooth[k] + (target - p->smooth[k]) * step, kMin[k], kMax[k]));
      }
    }
    const float dry_l = p->in_l ? finite_or(p->in_l[i], 0.0f) : 0.0f;
    const float dry_r = p->in_r ? finite_or(p->in_r[i], 0.0f) : 0.0f;
    float l = dry_l, r = dry_r;
    process_plugin(p, dry_l, dry_r, &l, &r);
    p->out_l[i] = clampf(zap(soft_limit(l)), -1.0f, 1.0f);
    p->out_r[i] = clampf(zap(soft_limit(r)), -1.0f, 1.0f);
  }
}

static void cleanup(LV2_Handle instance) {
  Plugin* p = static_cast<Plugin*>(instance);
  if (p) free(p);
}

static const LV2_Descriptor descriptor = {kUri, instantiate, connect_port, activate, run, nullptr, cleanup, nullptr};

extern "C" LV2_SYMBOL_EXPORT const LV2_Descriptor* lv2_descriptor(uint32_t index) {
  return index == 0 ? &descriptor : nullptr;
}
