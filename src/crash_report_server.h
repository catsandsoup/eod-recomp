// The crash server's address and PUBLIC key. Only a key made to be public (sb_publishable_...) may ever stand here:
// it can add a report and nothing else (tools/crash_server/schema.sql). Empty address: reports wait in the outbox.
#pragma once
namespace crash_reports {
inline constexpr const char *kServer = "https://jgeivgrcoygnrozsiqxa.supabase.co";
inline constexpr const char *kPublicKey = "sb_publishable_iWmoSohwxihIBtDliZNXGw_8fb6Lyyv";
}  // namespace crash_reports
