# HF upstream record

This repository is a Hello-Friend-LLC fork of a third-party plugin, imported under
the HF_Plugins convention (DOC-0073). HF changes live on branch `hf-5-8` only.

| Field | Value |
|---|---|
| Upstream URL | https://github.com/Mithril0rd/uespec-public |
| Upstream branch | `main` |
| Pinned upstream SHA | `8244ccde87166de2792cc2fbf0e282f4903fe2bb` |
| Upstream commit date | 2026-04-29 |
| Fork import date | 2026-10-16 |
| License (SPDX) | Apache-2.0 (see `LICENSE`) |
| HF branch | `hf-5-8` (UE 5.8.3 port and HF changes) |
| Companion backend | https://github.com/Hello-Friend-LLC/uespec-mcp (branch `hf-main`) |

## HF changes on `hf-5-8` (WI-1832)

All additions are default-off: with no extension registered the compiler behaves as upstream (UESpec suite: 93 `UESpec.*` + 5 `HF.UISpec` tests; two tests, `UESpec.Compiler.Compile.FailureCleansUpAsset` and `UESpec.Compiler.AssetIdentity.FailedUpdateRestoresPrevious`, fail identically with and without these commits: `Ensure condition failed: bIsMigratingSerializedData [WidgetBlueprintCompiler.cpp]`).

| Commit | Change |
|---|---|
| `8d56e67` | Compiler extension seam `IUESpecCompilerExtension` (`Source/UESpecEditor/Public/Compiler/UESpecCompilerExtension.h`, `FUESpecCompilerExtensions::Register/Unregister/GetAll`, first answer wins). Nine hooks, each default = upstream behaviour: `ResolveParentClass(Kind, Root)`, `IsValidWidgetId`, `IsOwned`, `MarkOwned`, `CanRebuildInPlace` (new error `TARGET_REBUILD_REFUSED`), `ResetCompilerOwnedDefaults`, `ResolveViewModelGetter`, `ValidateRoot`, `PostBuild` (returns `bool`; `false` fails the compile through `FailCompile` before the save). Call sites are all in `UESpecCompilerSubsystem.cpp` plus `UESpecEventGraphBuilder.cpp` (`ResolveBuildContext`). |
| `c632305` | Tenth hook `IsUpToDate` (early-out before a build; the asset action is then `unchanged`). |
| (WI-1832 us7a) | Eleventh hook `PreNormalize(Root, Result)`, called in `ValidateJsonText` after the parse and before `NormalizeJsonObject`, so validation, the spec hash and the build see the rewritten document (the HF host expands `hf.template` nodes there); any error it adds stops validation. |
| `9675636` | `UESpecRuntime` `UESpecTestRunner` (`Private/TestSpec/UESpecTestRunner.cpp`, `Public/TestSpec/UESpecTestRunner.h`): G13 fallback so a test spec runs against the MVVM view's viewmodel. |

Not hooked on purpose: `UESpecBindingBuilder.cpp` `ApplyBindingDefaults` (an HF spec's `hf.parentClass` makes `ValidateRoot` reject root viewmodel and actions), the runtime `GetRootViewModel` fallback, and the VM-base `IsChildOf(UUESpecViewModelBase)` check (the HF extension authors the view in `PostBuild` from `hf.bindings`, so that path is never reached).

The consumer is `HF_UISpec/Source/HF_UISpecCompiler` (module `HF_UISpecCompiler`): `hf.parentClass`, `hf.props`, `hf.bindings` (`{viewModel, name, items[{field, widget, property, mode = OneWay}]}`) and `hf.preview` (`{screen, mockTable, hook, states[{state, row, title, description}]}`) are HF schema keys in `uespec-mcp` `uispec.schema.json` (branch `hf-main`). The MVVM view it creates carries package metadata `HFUISpecMvvmView`, which lets `CanRebuildInPlace` replace a spec-generated view and still refuse a hand-made one. Codes: `VM_CLASS_WRONG_BASE`, `BINDWIDGET_MISSING`, `BINDING_FIELD_MISSING`, `RAW_FONT_FORBIDDEN`, `BINDING_MODE_UNSUPPORTED`, `NESTED_WIDGET_MISSING`, `HF_DEPENDS_ON_MISSING`.

P4 additions in the consumer (no UESpec code change): `hf.dependsOn` (package paths of nested user widgets; every nested user widget must be listed, else `HF_DEPENDS_ON_MISSING`, and an unresolved entry is `NESTED_WIDGET_MISSING`; UESpec itself resolves nested WBP class paths on source, so `hf.dependsOn` is validation and ordering input only, with depth-first ordering done by the caller) and `UHF_UISpecCompilerLibrary::AdoptWidgetBlueprint` (stamps an existing WBP as spec-owned so the next compile rebuilds it in place with GUIDs kept) plus `DescribeWidgetTree` (native tree oracle).

Update procedure: `git remote add upstream https://github.com/Mithril0rd/uespec-public.git`,
fetch, merge `upstream/main` into `hf-5-8`, push, then bump the gitlink in HF_Plugins
(`Docs/UESPEC_UPDATE_ROLLBACK.md`). Keep local patches as minimal, upstream-PR-shaped commits.
