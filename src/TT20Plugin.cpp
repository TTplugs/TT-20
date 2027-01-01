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

#if TT20_PLUGIN == P_WOBBLE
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
#elif TT20_PLUGIN == P_FLUX
static const char* kUri = "urn:asier:lv2:tt200-flux";
enum { PARAM_COUNT = 11 };
static const float kMin[PARAM_COUNT] = {0.0f, -18.0f, 0.0f, 20.0f, 0.0f, 2000.0f, 0.0f, -1.0f, 0.0f, -18.0f, 0.0f};
static const float kMax[PARAM_COUNT] = {1.0f, 18.0f, 1.0f, 2000.0f, 1.0f, 20000.0f, 1.0f, 1.0f, 1.0f, 18.0f, 2.0f};
static const float kDef[PARAM_COUNT] = {1.0f, 0.0f, 1.0f, 30.0f, 0.0f, 18000.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
static const uint8_t kInt[PARAM_COUNT] = {0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0};
#else
static const char* kUri = "urn:asier:lv2:tt20-noise";
enum { PARAM_COUNT = 7 };
static const float kMin[PARAM_COUNT] = {0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f};
static const float kMax[PARAM_COUNT] = {8.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
static const float kDef[PARAM_COUNT] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
static const uint8_t kInt[PARAM_COUNT] = {1, 0, 0, 0, 0, 1, 0};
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


#if TT20_PLUGIN == P_SPACE
static const float kNoteFreqs[12] = {220.0f, 233.082f, 246.942f, 261.626f, 277.183f, 293.665f,
                                     311.127f, 329.628f, 349.228f, 369.994f, 391.995f, 415.305f};
#endif

#if TT20_PLUGIN == P_WOBBLE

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

#if TT20_PLUGIN == P_WOBBLE
  void* storage;
  float *buf_l, *buf_r;
  uint32_t write, mask, filled;
  float fade, width, centre;
  float wow_phase, flutter_phase1, flutter_phase2, flutter_phase3;
  float wow_rand, flutter_noise;
#elif TT20_PLUGIN == P_DISTORT
  OnePole lp_l, lp_r, hp_l, hp_r;
  float hp_x_l, hp_y_l, hp_x_r, hp_y_r;
  struct Channel {
    float transformer, fuzz, prev, centre, half, dc, fold;
  } channel[2];
  float weights[6], type_step, dc_step, fold_step;
  FluxState flux;
#elif TT20_PLUGIN == P_DIGITAL
  OnePole lp_l, lp_r, hp_l, hp_r, smooth_l, smooth_r;
  float hp_x_l, hp_y_l, hp_x_r, hp_y_r;
  float held_l, held_r, peak_l, peak_r, release;
  double phase;
  FluxState flux;
#elif TT20_PLUGIN == P_SPACE
  void* storage;
  float *pd[2], *line[2][12];
  uint32_t pd_mask, mask, pos, tick[12];
  float lattice[2][12], gain[12], period[12], phase_s[12], phase_c[12];
  float cached_decay, unit_gain, width;
  double phase;
  OnePole low[2];
  Hp1 high[2];
  bool initialized;
#elif TT20_PLUGIN == P_MAGNETIC
  uint32_t events, wear_rng;
  double wait, wear_wait;
  float wear, wear_target, wear_side, side_target;
  float flutter, harmonic, flutter_noise, side_noise, width;
  uint32_t pos, length;
  float depth, side, low[2], low_step, wear_step, slew;
#elif TT20_PLUGIN == P_FLUX
  OnePole lp_l, lp_r, tone_l, tone_r, mid_l, mid_r;
  Hp1 hp_l1, hp_l2, hp_r1, hp_r2;
  Hp1 body_hp[2];
  OnePole body_lp[2];
  bool ready;
#else
  float pink[3], brown, hp_x, hp_y, hum_phase, am_phase;
  OnePole lp1, lp2;
  float env_follow, env_duck;
  float duck_attack, duck_release, follow_step;
  FluxState flux;
  float click_env[8], click_amp[8];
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
static __attribute__((unused)) float soft_limit(float x) { return fast_tanh(x * 1.12f); }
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
// Six-point Lagrange, centred on the two samples around the read head.
// Split the small delay before wrapping to avoid loss of fractional precision.
static float read_delay(const float* buf,uint32_t write,uint32_t mask,float delay) {
  const uint32_t n=uint32_t(delay);
  const float f=delay-float(n);
  const uint32_t i=write-n;
  const float a=f+2, b=f+1, c=f, d=f-1, e=f-2, g=f-3;
  return (-b*c*d*e*g*buf[(i+2)&mask]+5*a*c*d*e*g*buf[(i+1)&mask]
          -10*a*b*d*e*g*buf[i&mask]+10*a*b*c*e*g*buf[(i-1)&mask]
          -5*a*b*c*d*g*buf[(i-2)&mask]+a*b*c*d*e*buf[(i-3)&mask])/120.f;
}
#endif

#if TT20_PLUGIN == P_DIGITAL
// Signed mid-rise quantizer. Index the two halves separately so all 24
// bits are representable even next to +1. Saturate before conversion.
static float digital_code(float x,float half) {
  const float index=fminf(floorf(fabsf(x)*half),half-1.f);
  return copysignf((index+.5f)/half,x);
}

#endif
static void process_plugin(Plugin* p, float dry_l, float dry_r, float* out_l, float* out_r) {
  const float sr = sample_rate(p);

#if TT20_PLUGIN == P_WOBBLE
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
  // Keep the centre stationary as Depth moves. Both heads share the same
  // transport. Stereo gradually offsets the right modulation phase.
  p->width+=(stereo-p->width)*(1.f-expf(-1.f/(.012f*sr)));
  auto position=[&](float width) {
    const float w=sinf(kTwoPi*(p->wow_phase+width/120.f));
    const float offset=width/20.f;
    const float f=(sinf(kTwoPi*(p->flutter_phase1+offset))
        +.3f*sinf(kTwoPi*(p->flutter_phase2+.05f+2*offset))
        +.1f*sinf(kTwoPi*(p->flutter_phase3+.13f+3*offset)))/1.4f;
    const float wow=w*(1-flux)+p->wow_rand*flux;
    const float flutter=f*(1-flux)+p->flutter_noise*flux;
    return p->centre+sr*depth*(.003f*(1-bal)*wow+.00030f*bal*flutter);
  };
  const uint32_t w=p->write;
  p->write=(w+1u)&p->mask;
  if (p->filled<p->mask) ++p->filled;
  if (depth==0 || mix==0 || p->filled<2*p->centre+4) {
    p->fade=0;
    *out_l=dry_l;
    *out_r=dry_r;
    return;
  }
  p->fade=clampf(p->fade+1.f/(.012f*sr),0.f,1.f);
  const float amt=mix*p->fade*p->fade*(3.f-2.f*p->fade);
  const float left=position(0);
  const float right=p->width==0 ? left : position(p->width);
  const float wet_l=read_delay(p->buf_l,w,p->mask,left);
  const float wet_r=read_delay(p->buf_r,w,p->mask,right);
  *out_l=clampf(dry_l+amt*(wet_l-dry_l),-1.f,1.f);
  *out_r=clampf(dry_r+amt*(wet_r-dry_r),-1.f,1.f);

#elif TT20_PLUGIN == P_DISTORT
  const int type = nearest_int(p->smooth[0]);
  const float amount = p->smooth[1], focus_lo = p->smooth[2], focus_hi = p->smooth[3], mix = p->smooth[4], flux = p->smooth[5];
  update_flux(p, &p->flux, flux, 0.5f, 3.0f);
  const float drive = clampf(amount * p->flux.val, 0.0f, 1.0f);
  float low_l = lp_tick(&p->lp_l, dry_l, focus_hi, sr);
  float low_r = lp_tick(&p->lp_r, dry_r, focus_hi, sr);
  float band_l = hp_tick(&p->hp_x_l, &p->hp_y_l, low_l, focus_lo, sr);
  float band_r = hp_tick(&p->hp_x_r, &p->hp_y_r, low_r, focus_lo, sr);
  // Crossfade curves, keeping both dynamic models warm during switches.
  for(int i=0;i<6;++i) {
    p->weights[i]+=((i==type ? 1.f:0.f)-p->weights[i])*p->type_step;
    if (p->weights[i]<1.e-7f) p->weights[i]=0;
  }
  const float g=1.f+24.f*drive*drive;
  const float fold_g=1.f+6.f*drive*drive;
  const float blend=mix*drive;
  auto channel=[&](Plugin::Channel& s,float dry,float band) {
    // At twice the sample rate the poles must multiply to 0.30 and 0.75.
    auto delta=[&](float x) {
      const float v=x*g;
      s.transformer=zap(s.transformer+(v-s.transformer)*(1.f-sqrtf(.30f)));
      s.fuzz=zap(s.fuzz+(fast_tanh(v*2.5f)-s.fuzz)*(1.f-sqrtf(.75f)));
      float y=0;
      for(int k=0;k<6;k++) {
        const float w=p->weights[k];
        if (!w && k!=4) continue;
        float z;
        switch(k) {
          case 0: z=v/(1.f+(v>=0 ? 1.f:.72f)*fabsf(v)); break;
          case 1: z=fast_tanh(.85f*s.transformer); break;
          case 2: z=fast_tanh((v>0 ? v:.18f*v)*1.8f); break;
          case 3: z=fast_tanh(v); break;
          case 4: {
            const float u=x*fold_g;
            z=fabsf(u+1.f)-fabsf(u-1.f)-u;
            break;
          }
          default: z=s.fuzz;
        }
        // Reference trims at half and full drive, interpolated in amplitude.
        constexpr float half[6]={.303f,.228f,.263f,.212f,.40f,.196f};
        constexpr float full[6]={.186f,.168f,.18f,.167f,.245f,.182f};
        const float gain=drive<.5f ? 1.f+(half[k]-1.f)*(2.f*drive)
                                    : half[k]+(full[k]-half[k])*(2.f*drive-1.f);
        float shaped=z*gain;
        if (k==4) {
          // Smooth the folded difference only. Keep the low-drive linear path.
          s.fold=zap(s.fold+(shaped-x-s.fold)*p->fold_step);
          shaped=x+s.fold;
        }
        y+=w*shaped;
      }
      return y-x;
    };
    const float mid=delta(.5f*(s.prev+band));
    const float end=delta(band);
    // Symmetric low-pass on the difference only. No delay in the dry path.
    const float diff=.25f*(s.half+2.f*s.centre+mid);
    s.prev=band;
    s.half=mid;
    s.centre=end;
    s.dc=zap(s.dc+p->dc_step*(diff-s.dc));
    if (blend==0) return dry;
    return clampf(dry+blend*(diff-s.dc),-1.f,1.f);
  };
  *out_l=channel(p->channel[0],dry_l,band_l);
  *out_r=channel(p->channel[1],dry_r,band_r);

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
  // Same clock convention as Origen. Preserve phase on rate changes.
  const float floor_rate=fminf(sr,4000.f);
  const float hz=srr_amt>=1.f ? floor_rate : sr*powf(floor_rate/sr,srr_amt);
  p->phase+=hz;
  if (p->phase>=sr) {
    p->phase-=sr;
    p->held_l=band_l;
    p->held_r=band_r;
  }
  const int bits=24-nearest_int(bits_amt*23.f);
  const float half=float(1u<<(bits-1));
  // Continuous interpolation from fully open to a 1.2 kHz reconstruction
  // filter. Solve the one-pole half-power equation in the digital domain.
  float alpha=1.f;
  if (smooth>0) {
    const float top=.45f*sr;
    const float fc=top*powf(fminf(1200.f,top)/top,smooth);
    const float u=sinf(.5f*kTwoPi*fc/sr);
    const float a=2.f*u/(sqrtf(1.f+u*u)+u);
    alpha=a+(1.f-a)*(1.f-smooth)*(1.f-smooth);
  }
  auto render=[&](float dry,float rest,float held,float& peak,OnePole& state) {
    peak=zap(fmaxf(fabsf(held),peak*p->release));
    // The first nonzero code must not turn a fading tail into a loud drone.
    const float guard=fminf(1.f,peak*2.f*half);
    const float q=bits_amt==0 ? held : digital_code(held,half)*guard;
    state.z=alpha==1.f ? q : zap(state.z+alpha*(q-state.z));
    if (amount==0 || mix==0) return dry;
    const float wet=rest+state.z;
    return clampf(mix==1.f ? wet : dry+mix*(wet-dry),-1.f,1.f);
  };
  *out_l=render(dry_l,rest_l,p->held_l,p->peak_l,p->smooth_l);
  *out_r=render(dry_r,rest_r,p->held_r,p->peak_r,p->smooth_r);

#elif TT20_PLUGIN == P_SPACE
  const float amount = p->smooth[0], decay = p->smooth[1], predelay = p->smooth[2];
  const float focus_lo = p->smooth[3], focus_hi = p->smooth[4], stereo = p->smooth[5], flux = p->smooth[6];
  const uint32_t w=p->pos++;
  const float delay=predelay*(sr*.001f);
  const uint32_t whole=uint32_t(delay);
  const float frac=delay-whole;
  p->pd[0][w&p->pd_mask]=dry_l;
  p->pd[1][w&p->pd_mask]=dry_r;
  auto early=[&](int ch){
    const float a=p->pd[ch][(w-whole)&p->pd_mask];
    return a+frac*(p->pd[ch][(w-whole-1)&p->pd_mask]-a);
  };
  const float l=early(0), r=early(1), mono=.5f*(l+r);
  p->width+=(stereo-p->width)*(1.f-expf(-1.f/(.012f*sr)));
  const float input[2]={mono+p->width*(l-mono),mono+p->width*(r-mono)};
  if(decay!=p->cached_decay) {
    // At -60 dB after Decay seconds, an N-sample path loses exp(N*log_g).
    const float log_g=-6.907755279f/(sr*decay);
    p->unit_gain=expf(log_g);
    for(int i=0;i<12;i++) p->gain[i]=expf(log_g*p->tick[i]);
    p->cached_decay=decay;
  }
  p->phase+=(.08+.32*flux)/sr;
  if(p->phase>=1.) p->phase-=1.;
  const float si=sinf(kTwoPi*float(p->phase)), co=cosf(kTwoPi*float(p->phase));
  float taps[2][12], sum[2]={};
  for(int i=0;i<12;i++) {
    const float mod=si*p->phase_c[i]+co*p->phase_s[i];
    const float period=p->period[i]/(1.f+.004f*flux*mod);
    for(int ch=0;ch<2;ch++) {
      // Fixed integer tap plus a normalized all-pass. The scattering
      // matrix preserves energy even while its coefficients are changing.
      const float f=period/(1.f+.005f*ch*p->width)-p->tick[i];
      const float a=(1.f-f)/(1.f+f);
      const float b=sqrtf(1.f-a*a);
      const float x=p->gain[i]*p->line[ch][i][(w-p->tick[i])&p->mask];
      const float y=p->lattice[ch][i];
      const float d=a*x+b*y;
      p->lattice[ch][i]=zap((b*x-a*y)*p->unit_gain);
      taps[ch][i]=d;
      sum[ch]+=d;
    }
  }
  float wet[2];
  for(int ch=0;ch<2;ch++) {
    for(int i=0;i<12;i++) {
      const float feedback=taps[ch][i];
      // Bound sustained resonant excitation without changing small signals.
      const float v=input[ch]+feedback;
      const float excess=fabsf(v)-1.f;
      p->line[ch][i][w&p->mask]=zap(excess>0 ? copysignf(1.f+excess/(1.f+excess),v) : v);
    }
    // Focus colours the return once, outside the feedback path.
    const float filtered=lp_tick(&p->low[ch],sum[ch]/12.f,focus_hi,sr);
    wet[ch]=hp_tick(&p->high[ch].x1,&p->high[ch].y1,filtered,focus_lo,sr);
  }
  *out_l=amount==0 ? dry_l : clampf(dry_l+wet[0]*amount,-1.f,1.f);
  *out_r=amount==0 ? dry_r : clampf(dry_r+wet[1]*amount,-1.f,1.f);

#elif TT20_PLUGIN == P_MAGNETIC
  const float amount = p->smooth[0], bal = p->smooth[1], rate = p->smooth[2], drops = p->smooth[3];
  const int stereo = nearest_int(p->smooth[4]);
  const float flux = p->smooth[5];
  // Run the contact clock even during bypass. Its independent random
  // stream keeps timing independent of Stereo and of flutter sample count.
  const double dt=1.0/sr;
  p->wear_wait-=dt;
  if (p->wear_wait<=0) {
    p->wear_wait+=.5+4.5*rand_uni(&p->wear_rng);
    p->wear_target=rand_uni(&p->wear_rng);
    p->side_target=rand_bi(&p->wear_rng);
  }
  p->wear+=(p->wear_target-p->wear)*p->wear_step;
  p->wear_side+=(p->side_target-p->wear_side)*p->wear_step;
  p->width+=clampf(stereo-p->width,-p->slew,p->slew);
  p->flutter=wrap01(p->flutter+rate/sr);
  p->harmonic=wrap01(p->harmonic+1.7f*rate/sr);
  const float alpha=onepole_alpha(.3f*rate,sr);
  p->flutter_noise+=(rand_bi(&p->rng)-p->flutter_noise)*alpha;
  p->side_noise+=(rand_bi(&p->rng)-p->side_noise)*alpha;
  const float wave=.7f*sinf(kTwoPi*p->flutter)+.3f*sinf(kTwoPi*(p->harmonic+.08f));
  const float fl=wave*(1.f-flux)+flux*p->flutter_noise;
  const float fl_side=.15f*((1.f-flux)*cosf(kTwoPi*p->flutter)+flux*p->side_noise);

  // Integrated event rate: at full Drops the mean idle time is 0.5 s.
  if (!p->length) {
    p->wait-=2.0*drops*dt;
    if (p->wait<=0) {
      p->wait+=.5+rand_uni(&p->events);
      p->length=uint32_t((.005f+.095f*rand_uni(&p->events))*sr+.5f);
      p->depth=.70f+.25f*rand_uni(&p->events);
      p->side=.12f*rand_bi(&p->events);
      p->pos=0;
    }
  }
  float contact=0;
  if (p->length) {
    const float t=float(p->pos)/float(p->length-1);
    const float u=t<.15f ? t/.15f : t<.7f ? 1.f : (1.f-t)/.3f;
    contact=drops*u*u*(3.f-2.f*u);
    if (++p->pos==p->length) p->length=0;
  }
  auto render=[&](int ch,float dry) {
    const float side=ch ? p->width : -p->width;
    const float wear=(1.f-bal)*clampf(p->wear*(1.f+.15f*side*p->wear_side),0,1);
    const float movement=bal*.5f*(1.f+clampf(fl+side*fl_side,-1,1));
    const float loss=contact*clampf(p->depth+side*p->side,0,1);
    // Loss of treble and reduction in level follow the same contact envelope.
    p->low[ch]=zap(p->low[ch]+p->low_step*(dry-p->low[ch]));
    const float dark=1.f-(1.f-.45f*wear)*(1.f-loss);
    const float gain=(1.f-.4f*wear)*(1.f-.45f*movement)*(1.f-loss);
    const float wet=(dry+dark*(p->low[ch]-dry))*gain;
    if (amount==0) return dry;
    return clampf(dry+amount*(wet-dry),-1.f,1.f);
  };
  *out_l=render(0,dry_l);
  *out_r=render(1,dry_r);

#elif TT20_PLUGIN == P_FLUX
  // Local master only. Gains scale in dB. EQ and M/S depth interpolate
  // from identity. At full Master, Width=2 is intentional side monitoring.
  const float master=p->smooth[0];
  const float input=db_to_gain(master*p->smooth[1]);
  const float output=db_to_gain(master*p->smooth[9]);
  const float eq=p->smooth[2]*master;
  const float hp=p->smooth[3], lp=p->smooth[5];
  const float tone=p->smooth[7];
  const float low_g=db_to_gain(-8.f*tone), high_g=db_to_gain(8.f*tone);
  const float body_g=db_to_gain(12.f*tone)-1.f;
  auto blend=[](float x,float y,float a){return a==0 ? x : a==1 ? y : x+a*(y-x);};
  auto filter=[&](float dry,int ch,Hp1& first,Hp1& second,OnePole& low,OnePole& hard,OnePole& tilt) {
    // Update every stage through switches to avoid stale filter histories.
    const float x=dry*input;
    const float high=hp_tick(&first.x1,&first.y1,x,hp,sr);
    const float h=blend(high,hp_tick(&second.x1,&second.y1,high,hp,sr),p->smooth[4]);
    const float soft=lp_tick(&low,h,lp,sr);
    const float band=blend(soft,lp_tick(&hard,soft,lp,sr),p->smooth[6]);
    const float bass=lp_tick(&tilt,band,1000.f,sr);
    auto& bp=p->body_hp[ch];
    const float body=lp_tick(&p->body_lp[ch],hp_tick(&bp.x1,&bp.y1,band,350.f,sr),3500.f,sr);
    const float tilted=band+bass*(low_g-1.f)+(band-bass)*(high_g-1.f);
    return blend(x,blend(tilted,band+body*body_g,p->smooth[8]),eq);
  };
  const float l=filter(dry_l,0,p->hp_l1,p->hp_l2,p->lp_l,p->mid_l,p->tone_l);
  const float r=filter(dry_r,1,p->hp_r1,p->hp_r2,p->lp_r,p->mid_r,p->tone_r);
  if(master==0) { *out_l=dry_l; *out_r=dry_r; return; }
  const float width=1.f+master*(p->smooth[10]-1.f);
  const float mid=.5f*(l+r)*fminf(1.f,2.f-width);
  const float side=.5f*(l-r)*fminf(1.f,width);
  *out_l=clampf((width==1 ? l : mid+side)*output,-1.f,1.f);
  *out_r=clampf((width==1 ? r : mid-side)*output,-1.f,1.f);
#else
  const int type = nearest_int(p->smooth[0]);
  const float vol = p->smooth[1];
  const float tone = p->smooth[2];
  const float follow = p->smooth[3];
  const float duck = p->smooth[4];
  const float flux = p->smooth[6];
  const float env_in = fabsf(dry_l) > fabsf(dry_r) ? fabsf(dry_l) : fabsf(dry_r);
  // Detect on the original stereo input, never on the added noise.
  p->env_follow = zap(p->env_follow + (env_in-p->env_follow)*p->follow_step);
  const float duck_step=env_in>p->env_duck ? p->duck_attack : p->duck_release;
  p->env_duck=zap(p->env_duck+(env_in-p->env_duck)*duck_step);
  // Port 9 is reserved. The host orders this independent insert.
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

#endif
}

static void reset_dsp(Plugin* p) {
  if (!p) return;
  const float sr = sample_rate(p);
#if TT20_PLUGIN == P_WOBBLE
  void* storage=p->storage;
  const uint32_t mask=p->mask;
#elif TT20_PLUGIN == P_SPACE
  void* storage=p->storage;
  const uint32_t pd=p->pd_mask+1, span=p->mask+1;
#endif
  const float* in_l = p->in_l;
  const float* in_r = p->in_r;
  float* out_l = p->out_l;
  float* out_r = p->out_r;
  const float* controls[PARAM_COUNT];
  for (uint32_t i = 0; i < PARAM_COUNT; ++i) controls[i] = p->controls[i];
  memset(p, 0, sizeof(Plugin));
  p->sr = sr;
#if TT20_PLUGIN == P_WOBBLE
  p->storage=storage;
  p->mask=mask;
  p->centre=.003f*sr+3.f;
  p->buf_l=reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(storage)+63u)&~uintptr_t(63));
  p->buf_r=p->buf_l+mask+1;
  memset(p->buf_l,0,2*(mask+1)*sizeof(float));
#elif TT20_PLUGIN == P_SPACE
  p->storage=storage;
  p->pd_mask=pd-1;
  p->mask=span-1;
  float* base=reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(storage)+63u)&~uintptr_t(63));
  memset(base,0,(2*pd+24*span)*sizeof(float));
  for(int ch=0;ch<2;ch++) {
    p->pd[ch]=base+ch*pd;
    for(int i=0;i<12;i++) p->line[ch][i]=base+2*pd+(12*ch+i)*span;
  }
  for(int i=0;i<12;i++) {
    p->period[i]=sr/kNoteFreqs[i];
    // Keep at least half a sample in the fractional section at maximum detune.
    p->tick[i]=uint32_t(p->period[i]/(1.004f*1.005f)-.5f);
    p->phase_s[i]=sinf(kTwoPi*i*.071f);
    p->phase_c[i]=cosf(kTwoPi*i*.071f);
  }
#endif
  p->in_l = in_l;
  p->in_r = in_r;
  p->out_l = out_l;
  p->out_r = out_r;
  for (uint32_t i = 0; i < PARAM_COUNT; ++i) {
    p->controls[i] = controls[i];
    p->smooth[i] = kDef[i];
  }
#if TT20_PLUGIN == P_NOISE
  // Fast response to transients, slower return between drum hits.
  p->duck_attack=1.f-expf(-1.f/(.002f*sr));
  p->duck_release=1.f-expf(-1.f/(.090f*sr));
  p->follow_step=onepole_alpha(12.f,sr);
#elif TT20_PLUGIN == P_DISTORT
  p->weights[0]=1.f;
  p->type_step=1.f-expf(-1.f/(sr*.003f));
  p->fold_step=onepole_alpha(6000.f,2.f*sr);
  p->dc_step=onepole_alpha(12.f,sr);
#elif TT20_PLUGIN == P_DIGITAL
  p->release=expf(-1.f/(sr*.020f));
#endif
  p->rng = 0x54543230u + static_cast<uint32_t>(TT20_PLUGIN) * 0x1020304u;
#if TT20_PLUGIN == P_NOISE || TT20_PLUGIN == P_DISTORT || TT20_PLUGIN == P_DIGITAL
  p->flux.val = 1.0f;
  p->flux.target = 1.0f;
  p->flux.next = 1u;
#elif TT20_PLUGIN == P_MAGNETIC
  p->events=p->rng^0xaed31421u;
  p->wear_rng=p->rng^0x39c510c7u;
  p->wait=.5+rand_uni(&p->events);
  p->wear_wait=0;
  p->low_step=onepole_alpha(1800.f,sr);
  p->wear_step=1.f-expf(-kTwoPi*.35f/sr);
  p->slew=1.f/(.012f*sr);
#elif TT20_PLUGIN == P_FLUX
  p->ready=false;
#endif
}

static LV2_Handle instantiate(const LV2_Descriptor*, double rate, const char*, const LV2_Feature* const*) {
  Plugin* p = static_cast<Plugin*>(malloc(sizeof(Plugin)));
  if (!p) return nullptr;
  memset(p, 0, sizeof(Plugin));
  p->sr = (finite_double(rate) && rate >= 1000.0 && rate <= 384000.0) ? static_cast<float>(rate) : kRefSampleRate;
  for (uint32_t i = 0; i < PARAM_COUNT; ++i) p->smooth[i] = kDef[i];
#if TT20_PLUGIN == P_WOBBLE
  // 6 ms maximum excursion + centre guard + interpolation and warm-up.
  // Power-of-two stride also aligns the second channel to 64 bytes.
  uint32_t size=64/sizeof(float);
  while (size<.006f*p->sr+12.f) size*=2;
  p->mask=size-1;
  p->storage=malloc(2*size*sizeof(float)+63);
  if (!p->storage) { free(p); return nullptr; }
#elif TT20_PLUGIN == P_SPACE
  uint32_t pd=64/sizeof(float),span=pd;
  while(pd<ceilf(.1f*p->sr)+2) pd*=2;
  while(span<=p->sr/kNoteFreqs[0]) span*=2;
  p->pd_mask=pd-1;
  p->mask=span-1;
  p->storage=malloc((2*pd+24*span)*sizeof(float)+63);
  if(!p->storage) { free(p); return nullptr; }
#endif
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
  // LV2 controls are scalar per block. Keep smoothing sample-accurate until
  // the original recurrence reaches a fixed point. No epsilon or snapping.
  unsigned moving[PARAM_COUNT], active=0;
  float block_target[PARAM_COUNT];
  for (unsigned j=0; j<PARAM_COUNT; ++j) {
    const float raw = clampf(p->controls[j]?*p->controls[j]:kDef[j], kMin[j], kMax[j]);
    block_target[j]=kInt[j]?float(nearest_int(raw)):quantize_2(raw);
  }
  auto advance_control = [&](unsigned k) {
    const float target=block_target[k];
#if TT20_PLUGIN == P_FLUX
      // The first sample uses the saved controls. Subsequent switches and
      // master/width changes ramp for at most 12 ms and reach exact endpoints.
      if (!p->ready) p->smooth[k]=target;
#else
      if (kInt[k]) p->smooth[k] = clampf(target, kMin[k], kMax[k]);
#endif
      else {
#if TT20_PLUGIN == P_WOBBLE
        if ((k==3 || k==5) && target==0.f) p->smooth[k]=0.f;
        p->smooth[k] = zap(clampf(p->smooth[k] + (target - p->smooth[k]) * step, kMin[k], kMax[k]));
#elif TT20_PLUGIN == P_DISTORT
        if ((k==1 || k==4) && target==0.f) p->smooth[k]=0.f;
        p->smooth[k] = zap(clampf(p->smooth[k] + (target - p->smooth[k]) * step, kMin[k], kMax[k]));
#elif TT20_PLUGIN == P_DIGITAL
        if (((k==0 || k==6) && target==0.f) ||
            fabsf(target-p->smooth[k])<.005f) p->smooth[k]=target;
        p->smooth[k] = zap(clampf(p->smooth[k] + (target - p->smooth[k]) * step, kMin[k], kMax[k]));
#elif TT20_PLUGIN == P_SPACE
        if(!p->initialized || (k==0 && target==0) || fabsf(target-p->smooth[k])<.005f)
          p->smooth[k]=target;
        p->smooth[k] = zap(clampf(p->smooth[k] + (target - p->smooth[k]) * step, kMin[k], kMax[k]));
#elif TT20_PLUGIN == P_MAGNETIC
        if(k==0 || k==3) {
          const float delta=target-p->smooth[k];
          p->smooth[k]=fabsf(delta)<=p->slew ? target : p->smooth[k]+copysignf(p->slew,delta);
          return;
        }
        p->smooth[k] = zap(clampf(p->smooth[k] + (target - p->smooth[k]) * step, kMin[k], kMax[k]));
#elif TT20_PLUGIN == P_FLUX
        const float delta=target-p->smooth[k];
        const float amount=(kMax[k]-kMin[k])/(.012f*sr);
        if(k==3 || k==5) {
          const float next=p->smooth[k]+delta*step;
          p->smooth[k]=(next==p->smooth[k] || fabsf(delta)<=.005f) ? target : next;
        } else p->smooth[k]=fabsf(delta)<=amount ? target : p->smooth[k]+copysignf(amount,delta);
#else
        // Explicit mute takes effect on the first frame, even after automation.
        if (k==1 && target==0.f) p->smooth[k]=0.f;
        p->smooth[k] = zap(clampf(p->smooth[k] + (target - p->smooth[k]) * step, kMin[k], kMax[k]));
#endif
      }
  };
  for (uint32_t i = 0; i < nframes; ++i) {
    if (!i) {
      for (unsigned j=0; j<PARAM_COUNT; ++j) {
        const float before=p->smooth[j];
        advance_control(j);
        if (p->smooth[j]!=before) moving[active++]=j;
      }
    } else {
      for (unsigned j=0; j<active; ++j) advance_control(moving[j]);
    }
#if TT20_PLUGIN == P_FLUX
    p->ready=true;
#endif
    const float dry_l = p->in_l ? finite_or(p->in_l[i], 0.0f) : 0.0f;
    const float dry_r = p->in_r ? finite_or(p->in_r[i], 0.0f) : 0.0f;
    float l = dry_l, r = dry_r;
#if TT20_PLUGIN == P_SPACE
    if(!p->initialized) { p->width=p->smooth[5]; p->initialized=true; }
#endif
    process_plugin(p, dry_l, dry_r, &l, &r);
#if TT20_PLUGIN == P_NOISE
    // Keep the generator running during mute so its timeline is repeatable.
    // Avoid saturating the dry bus. Bound only the active mix at full scale.
    p->out_l[i] = p->smooth[1]==0.f ? dry_l : clampf(l,-1.f,1.f);
    p->out_r[i] = p->smooth[1]==0.f ? dry_r : clampf(r,-1.f,1.f);
#else
    p->out_l[i]=l;
    p->out_r[i]=r;
#endif
  }
}

static void cleanup(LV2_Handle instance) {
  Plugin* p = static_cast<Plugin*>(instance);
#if TT20_PLUGIN == P_WOBBLE
  if (p) free(p->storage);
#elif TT20_PLUGIN == P_SPACE
  if(p) free(p->storage);
#endif
  if (p) free(p);
}

static const LV2_Descriptor descriptor = {kUri, instantiate, connect_port, activate, run, nullptr, cleanup, nullptr};

extern "C" LV2_SYMBOL_EXPORT const LV2_Descriptor* lv2_descriptor(uint32_t index) {
  return index == 0 ? &descriptor : nullptr;
}
