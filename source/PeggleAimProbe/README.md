# Peggle Aim Probe

This is a 32-bit DLL prototype. It only:

- Verifies the loading host is PE32.
- Verifies the host PE timestamp and `SizeOfImage`.
- Logs the verification result to `OutputDebugStringA`.
- Exposes `ProbeVerifyHostBuild` and `ProbeGetStatus` for a debugger or host-side loader.

It does not hook functions, patch instructions, write game memory, change files or
assets, proxy `ddraw.dll`, or implement aim/shot AI.

## Build

The repository preset produces the `PeggleAimProbe.dll` target:

```powershell
cmake --workflow --preset release-x86
```

The DLL will be under the CMake build output directory.

## Expected runtime build

The prototype refuses to report success unless all of these match the provided
runtime information:

- Architecture: PE32 / x86
- PE timestamp: `0x469B8AA5`
- `SizeOfImage`: `0x2F1000`

Status values:

- `0` - match
- `1` - host is not PE32
- `2` - timestamp mismatch
- `3` - `SizeOfImage` mismatch
- `4` - host unavailable
- `5` - malformed/unreadable PE

## Unverified live mapping

The log evidence is strong but not a confirmed runtime object graph:

- A log root plus `0xE0` appeared to align with aim labels as normalized radians.
- Source evidence identifies `LogicMgr::mUnk0xe0` as the normalized angle and
  `LogicMgr::SetGunAngle` normalizes it.
- The attached earlier reference called this field a degree angle. That reference
  conflicts with source evidence; the degree interpretation is not used here.
- The log root has not been conclusively identified as the `LogicMgr` instance.
- `Gun::mAngle` is at `+0x150`, `mGuidePoints` at `+0x1C4`, bouncy guide at
  `+0x194`, and `GetMaxGuideLength()` returns 40 or 80.
- `Gun::DrawGuide`, `Gun::DrawBouncyGuide`, and `Gun::UpdateBouncyGuide` are
  stubs in the decompilation. Their live implementations and guide-point
  semantics cannot be assumed from reconstructed source.

No runtime guide-point read or probe is implemented because no safe, verified
instance-address relationship has been established yet. In particular,
`LogicMgr + 0xE0` is not assumed to be `LogicMgr` in this prototype.
