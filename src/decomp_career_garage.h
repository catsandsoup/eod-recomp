// decomp_career_garage.h - Bit-exact C++ decompilation entry points for Task T8:
// Career Unlocks, Dealership, Extended Garage & Part Upgrades (SLUS_209.10).
//
// Each entry point runs through diff_run() so EOD_DIFF can verify 0 mismatches
// against the recompiled original while preserving all mod hooks in
// src/hle_career.cpp and src/career_upgrades.cpp.
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// 0x002E35F0 - AutoShopSetAvailable(out_vehicles[5], min_cap)
void decomp_auto_shop_set_available(void);

// 0x002E5200 - CareerCheckEveRankGate(rank, record_idx) -> int32_t (0/1)
void decomp_career_check_eve_rank_gate(void);

// 0x002E6C78 - CareerUpdateRankAfterEve(unused, results_ptr) -> int32_t new_rank
void decomp_career_update_rank_after_eve(void);

// 0x002E3BC8 - CareerCalcDepreciation(slot, $f12 damage) -> int32_t
void decomp_career_calc_depreciation(void);

// 0x002E3E70 - CareerGetUsedValue(slot) -> int32_t
void decomp_career_get_used_value(void);

// 0x002DFDF8 - CareerPartCompatMask(chassis_class) -> int32_t
void decomp_career_part_compat_mask(void);

// 0x002DED18 - CareerValidatePartPurchase(part_key, car_idx) -> int32_t
void decomp_career_validate_part_purchase(void);

// 0x002E1BB0 - CareerGarageGetCount() -> int32_t
void decomp_career_garage_get_count(void);

// 0x002E1BC0 - CareerGarageAddCar(vehicle_id)
void decomp_career_garage_add_car(void);

// 0x002E1380 - CareerGarageGetTuning(vehicle_id, dst_buf)
void decomp_career_garage_get_tuning(void);

#ifdef __cplusplus
}
#endif
