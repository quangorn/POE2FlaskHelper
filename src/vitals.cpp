#include "vitals.h"

#include "keys.h"
#include "vital_math.h"

namespace poe2 {

std::vector<VitalAction> evaluate(const std::array<VitalVals, kVitalCount>& samples,
                                  const Config& cfg, bool foreground,
                                  int64_t now_ms, VitalSendState& state,
                                  std::vector<VitalWait>* waits) {
    std::vector<VitalAction> actions;
    if (!foreground) return actions;   // SPEC §4.8: keys only to the foreground game
    for (int i = 0; i < kVitalCount; ++i) {
        const VitalCfg& d = cfg.vitals[i];
        if (!d.enabled) continue;                        // enabled:false -> ignored
        const VitalVals& v = samples[i];
        const int64_t unres = unreserved_amount(v.total, v.flat, v.pct);
        if (unres <= 0) continue;                        // SPEC §4.7 skip
        // SPEC §4.7 (multi-rule): every rule whose threshold is breached
        // (current*100 < threshold*unreserved, exact equality is NOT below)
        // competes against the ONE shared cooldown timer of this Vital: a send
        // by any rule re-arms all of them. The timer runs from the LAST SEND
        // (state.last_send), never from the moment a threshold was crossed.
        const VitalThresholdCfg* trigger = nullptr;   // deepest eligible rule
        const VitalThresholdCfg* pending = nullptr;   // rule expiring soonest
        int64_t pending_left = 0;
        const bool never_sent = state.last_send[i] == kNoSend;
        const int64_t elapsed = never_sent ? 0 : now_ms - state.last_send[i];
        for (const VitalThresholdCfg& rule : d.thresholds) {
            if (!below_threshold(v.current, rule.threshold, unres)) continue;
            if (never_sent || elapsed >= rule.cooldownMs) {
                if (!trigger || rule.threshold < trigger->threshold ||
                    (rule.threshold == trigger->threshold &&
                     rule.cooldownMs < trigger->cooldownMs)) {
                    trigger = &rule;
                }
            } else {
                const int64_t left = rule.cooldownMs - elapsed;
                if (!pending || left < pending_left ||
                    (left == pending_left && rule.threshold < pending->threshold)) {
                    pending = &rule;
                    pending_left = left;
                }
            }
        }
        if (!trigger && !pending) continue;             // above every threshold
        const int percent = percent_round(v.current, unres);  // press_line rounding
        if (!trigger) {
            // Below a threshold, cooldown not elapsed for any breached rule.
            // Reported as a VitalWait so the session can log it ONCE per window
            // (state.held_logged is the window flag; armed by the next send below).
            if (waits) {
                VitalWait w;
                w.vital = i;
                w.key = d.key;                       // the config string, no parse needed
                w.percent = percent;
                w.threshold = pending->threshold;
                w.remaining_ms = pending_left;
                w.first = !state.held_logged[i];
                state.held_logged[i] = true;
                waits->push_back(w);
            }
            continue;
        }
        const KeyResult kr = parse_key(d.key);   // config validation enforces a plain key
        if (!kr.ok) continue;                    // defensive: never with a validated config
        state.last_send[i] = now_ms;             // the shared timer restarts at this send
        state.held_logged[i] = false;            // SPEC §4.7 amendment: the window closes,
                                                 // the next window gets one info line
        VitalAction a;
        a.vital = i;
        a.key = d.key;
        a.vk = kr.key.vk;
        a.extended = kr.key.extended;
        a.percent = percent;
        a.threshold = trigger->threshold;
        actions.push_back(a);
    }
    return actions;
}

}  // namespace poe2
