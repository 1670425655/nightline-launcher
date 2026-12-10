// compat 接口重构（GTA5 ↔ libgtacompat 的 ABI 面）
// 游戏导入 749 个；界面导出 1234 个；界面 dlsym 名表 234 个

typedef struct compat_KeyInfo { int down; unsigned long key; } compat_KeyInfo;

/* ===== 游戏侧导入 ===== */
extern void _compat_AdmitMultiplayer(void);
extern void _compat_AppMemoryLimitMB(void);
extern void _compat_ArmExitTrace(void);
extern void _compat_ArtOk(void);
extern void _compat_BeginScriptGameplay(void);
extern void _compat_BootLogo(void);
extern void _compat_BootLogoProgress(void);
extern void _compat_CancelFreemodeFriendJoin(void);
extern void _compat_ClearFreemodeJoinTarget(void);
extern void _compat_ControllerConnected(void);
extern void _compat_CpuCount(void);
extern void _compat_DetailedLog(void);
extern void _compat_DisplayMaxFps(void);
extern void _compat_DumpAllThreads(void);
extern void _compat_FallbackGlyph(void);
extern void _compat_FallbackOutline(void);
extern void _compat_GameTextAsk(void);
extern void _compat_GameTextClose(void);
extern void _compat_GameTextResult(void);
extern void _compat_GetMetalLayer(void);
extern void _compat_GetSessionModelRules(void);
extern void _compat_GpuHasMeshShaders(void);
extern void _compat_HangReport(void);
extern void _compat_HeistLoad(void);
extern void _compat_HitchStacks(void);
extern void _compat_JobParse(void);
extern void _compat_JobSetStatus(void);
extern void _compat_L10nGame(void);
extern void _compat_LowPowerMode(void);
extern void _compat_MapPlacements(void);
extern void _compat_MapZoomTake(void);
extern void _compat_MediaClose(void);
extern void _compat_MediaOpen(void);
extern void _compat_MediaRead(void);
extern void _compat_MediaSeek(void);
extern void _compat_MemoryCaps(void);
extern void _compat_MemoryTier(void);
extern void _compat_ModGameplayAddon(void);
extern void _compat_ModNative(void);
extern void _compat_MovieClose(void);
extern void _compat_MovieDecode(void);
extern void _compat_MovieOpen(void);
extern void _compat_MovieReadAudio(void);
extern void _compat_MovieSeekAudio(void);
extern void _compat_NativeMetal(void);
extern void _compat_OnlineAskJoinPassword(void);
extern void _compat_OnlineCreatorAtStart(void);
extern void _compat_OnlineCreatorDone(void);
extern void _compat_OnlineCreatorOpen(void);
extern void _compat_OnlineCreatorTake(void);
extern void _compat_OnlineCreatorView(void);
extern void _compat_OnlineFreemode(void);
extern void _compat_OnlineFreemodeJoinTarget(void);
extern void _compat_OnlineFriendGrant(void);
extern void _compat_OnlineFriendPresence(void);
extern void _compat_OnlineFriendReceive(void);
extern void _compat_OnlineFriendsGeneration(void);
extern void _compat_OnlineHostProof(void);
extern void _compat_OnlineInheritWeaponRules(void);
extern void _compat_OnlineJoinProof(void);
extern void _compat_OnlineJoinTarget(void);
extern void _compat_OnlineLoadCash(void);
extern void _compat_OnlineLoadCharacter(void);
extern void _compat_OnlineLoadWeapons(void);
extern void _compat_OnlineMode(void);
extern void _compat_OnlineNameColour(void);
extern void _compat_OnlineNameGeneration(void);
extern void _compat_OnlineProfile(void);
extern void _compat_OnlinePublicAddress(void);
extern void _compat_OnlineReadFriends(void);
extern void _compat_OnlineRecordChat(void);
extern void _compat_OnlineSaveCash(void);
extern void _compat_OnlineSaveCharacter(void);
extern void _compat_OnlineSaveFriend(void);
extern void _compat_OnlineSaveOutfit(void);
extern void _compat_OnlineSaveWeapons(void);
extern void _compat_OnlineServerPlayerId(void);
extern void _compat_OnlineServerSpawn(void);
extern void _compat_OnlineServerTools(void);
extern void _compat_OnlineServerWeather(void);
extern void _compat_OnlineSetApparel(void);
extern void _compat_OnlineSetCounts(void);
extern void _compat_OnlineSetName(void);
extern void _compat_OnlineSetSessionInfo(void);
extern void _compat_OnlineSetTextures(void);
extern void _compat_OnlineSetWorkStatus(void);
extern void _compat_OnlineTakeChat(void);
extern void _compat_OnlineTakeCommand(void);
extern void _compat_OnlineTrainerRestricted(void);
extern void _compat_OnlineWeaponRules(void);
extern void _compat_OnlineWeaponRulesInEffect(void);
extern void _compat_OnlineWorkAddRound(void);
extern void _compat_OnlineWorkRounds(void);
extern void _compat_P2pActive(void);
extern void _compat_P2pAttach(void);
extern void _compat_P2pDetach(void);
extern void _compat_P2pJoin(void);
extern void _compat_P2pJoinNote(void);
extern void _compat_P2pJoinStatus(void);
extern void _compat_P2pLeave(void);
extern void _compat_P2pRoomTarget(void);
extern void _compat_P2pSend(void);
extern void _compat_P2pVirtualIp(void);
extern void _compat_PendingFreemodeFriend(void);
extern void _compat_PortraitFullscreen(void);
extern void _compat_PortraitMode(void);
extern void _compat_RecheckOnlineFriendPresence(void);
extern void _compat_ResolveFreemodeFriendJoin(void);
extern void _compat_ReturnToLauncher(void);
extern void _compat_RunMainEventLoop(void);
extern void _compat_ScreenShapedMode(void);
extern void _compat_ScriptGameplayAllowed(void);
extern void _compat_ScriptsOwnProcess(void);
extern void _compat_SessionModelRole(void);
extern void _compat_SetCrashContext(void);
extern void _compat_SetFatalMessage(void);
extern void _compat_SetFrameRateLimit(void);
extern void _compat_SetHudAbility(void);
extern void _compat_SetHudMinimap(void);
extern void _compat_SetHudPanel(void);
extern void _compat_SetMemoryReport(void);
extern void _compat_SetOverlayText(void);
extern void _compat_SetSessionWeaponCatalog(void);
extern void _compat_SetStance(void);
extern void _compat_SetTouchContext(void);
extern void _compat_SetTouchFeatures(void);
extern void _compat_SetTouchPointerRect(void);
extern void _compat_SetTouchPrompts(void);
extern void _compat_SetTouchSoftKey(void);
extern void _compat_SetTouchStickTargets(void);
extern void _compat_SetTrainerClothes(void);
extern void _compat_SetTrainerGuards(void);
extern void _compat_SetTrainerInteriors(void);
extern void _compat_SetTrainerPeds(void);
extern void _compat_SetTrainerVehicleMods(void);
extern void _compat_SetTrainerVehicles(void);
extern void _compat_SetTrainerWeapon(void);
extern void _compat_StageFreemodeFriendJoin(void);
extern void _compat_StanceTake(void);
extern void _compat_StatsInWorld(void);
extern void _compat_TakeCheat(void);
extern void _compat_TakeFreemodeHostRequest(void);
extern void _compat_TakeScreenshotRequest(void);
extern void _compat_TakeTrainerCommand(void);
extern void _compat_TestMouseButtons(void);
extern void _compat_ThermalState(void);
extern void _compat_TouchControlsShown(void);
extern void _compat_TouchLookTake(void);
extern void _compat_TouchScrollTake(void);
extern void _compat_TouchSetRadioStation(void);
extern void _compat_TouchZoomTake(void);
extern void _compat_TrainerOpenPage(void);
extern void _compat_TrainerSavePlace(void);
extern void _compat_TrainerToggles(void);
extern void _compat_UpdateSessionSpawnAccess(void);
extern void _compat_UpdateSessionTrainerAccess(void);
extern void _compat_Uptime(void);
extern void _compat_VoiceMicGeneration(void);
extern void _compat_VoiceMicMode(void);
extern void _compat_VoiceMicOn(void);
extern void _compat_VoicePushToTalk(void);
extern void _compat_VoiceRange(void);
extern void _compat_VoiceTalkMode(void);
extern void _compat_VoiceTalkToggle(void);
extern void _compat_VoiceTalkers(void);

/* ===== 界面侧额外导出（12.3 新增） ===== */
extern void _AcquireSRWLockExclusive(void);
extern void _AcquireSRWLockShared(void);
extern void _AddVectoredExceptionHandler(void);
extern void _AdjustTokenPrivileges(void);
extern void _AllocConsole(void);
extern void _AreFileApisANSI(void);
extern void _AttachConsole(void);
extern void _BPShowAccountFriends(void);
extern void _BeginPaint(void);
extern void _BitBlt(void);
extern void _BringWindowToTop(void);
extern void _CLSIDFromString(void);
extern void _CallWindowProcA(void);
extern void _CancelIo(void);
extern void _CancelIoEx(void);
extern void _ChangeDisplaySettingsA(void);
extern void _ChangeDisplaySettingsExA(void);
extern void _ChangeDisplaySettingsExW(void);
extern void _ChangeDisplaySettingsW(void);
extern void _CharLowerA(void);
extern void _CharLowerBuffA(void);
extern void _CharUpperA(void);
extern void _CharUpperBuffA(void);
extern void _CheckDlgButton(void);
extern void _CloseClipboard(void);
extern void _CoCreateGuid(void);
extern void _CoInitializeEx(void);
extern void _CoInitializeSecurity(void);
extern void _CoLockObjectExternal(void);
extern void _CoSetProxyBlanket(void);
extern void _CoTaskMemAlloc(void);
extern void _CoTaskMemFree(void);
extern void _CompareFileTime(void);
extern void _CopyFileA(void);
extern void _CopyFileW(void);
extern void _CreateCompatibleBitmap(void);
extern void _CreateCompatibleDC(void);
extern void _CreateDIBSection(void);
extern void _CreateDialogIndirectParamA(void);
extern void _CreateDirectoryA(void);
extern void _CreateEventExA(void);
extern void _CreateEventExW(void);
extern void _CreateEventW(void);
extern void _CreateFontIndirectA(void);
extern void _CreateMutexW(void);
extern void _CreatePipe(void);
extern void _CreateProcessA(void);
extern void _CreateProcessW(void);
extern void _CreateSemaphoreExA(void);
extern void _CreateSemaphoreExW(void);
extern void _CreateSemaphoreW(void);
extern void _CreateSolidBrush(void);
extern void _CreateToolhelp32Snapshot(void);
extern void _CreateWindowExA(void);
extern void _CryptAcquireContextA(void);
extern void _CryptGenRandom(void);
extern void _CryptReleaseContext(void);
extern void _DecodePointer(void);
extern void _DefWindowProcA(void);
extern void _DeleteObject(void);
extern void _DestroyIcon(void);
extern void _DestroyWindow(void);
extern void _DirectInputCreateW(void);
extern void _DirectSoundCaptureCreate8(void);
extern void _DirectSoundCreate8(void);
extern void _DispatchMessageA(void);
extern void _DrawIcon(void);
extern void _DrawTextA(void);
extern void _DuplicateHandle(void);
extern void _EmptyClipboard(void);
extern void _EnableMenuItem(void);
extern void _EnableWindow(void);
extern void _EncodePointer(void);
extern void _EndPaint(void);
extern void _EnumDisplayDevicesA(void);
extern void _EnumDisplayDevicesW(void);
extern void _EnumDisplayMonitors(void);
extern void _EnumDisplaySettingsA(void);
extern void _EnumDisplaySettingsExA(void);
extern void _EnumDisplaySettingsExW(void);
extern void _EnumProcessModulesEx(void);
extern void _EnumProcesses(void);
extern void _EnumWindows(void);
extern void _EqualRect(void);
extern void _ExitThread(void);
extern void _ExpandEnvironmentStringsA(void);
extern void _ExtEscape(void);
extern void _FillRect(void);
extern void _FindFirstFileA(void);
extern void _FindFirstFileExA(void);
extern void _FindFirstFileExW(void);
extern void _FindNextFileA(void);
extern void _FindWindowA(void);
extern void _FlashWindowEx(void);
extern void _FlsAlloc(void);
extern void _FlsFree(void);
extern void _FlsGetValue(void);
extern void _FlsSetValue(void);
extern void _FlushFileBuffers(void);
extern void _FlushInstructionCache(void);
extern void _FormatMessageW(void);
extern void _FreeConsole(void);
extern void _FreeEnvironmentStringsW(void);
extern void _GetACP(void);
extern void _GetActiveWindow(void);
extern void _GetAsyncKeyState(void);
extern void _GetCPInfo(void);
extern void _GetClassNameA(void);
extern void _GetClipCursor(void);
extern void _GetClipboardData(void);
extern void _GetCommandLineW(void);
extern void _GetComputerNameA(void);
extern void _GetComputerNameW(void);
extern void _GetConsoleCP(void);
extern void _GetConsoleMode(void);
extern void _GetCurrentDirectoryA(void);
extern void _GetCursor(void);
extern void _GetDIBits(void);
extern void _GetDialogBaseUnits(void);
extern void _GetDiskFreeSpaceExA(void);
extern void _GetDisplayConfigBufferSizes(void);
extern void _GetDlgItem(void);
extern void _GetDriveTypeA(void);
extern void _GetDriveTypeW(void);
extern void _GetEnvironmentStringsW(void);
extern void _GetEnvironmentVariableA(void);
extern void _GetEnvironmentVariableW(void);
extern void _GetExitCodeProcess(void);
extern void _GetExitCodeThread(void);
extern void _GetFileAttributesExA(void);
extern void _GetFileInformationByHandle(void);
extern void _GetFileTime(void);
extern void _GetFileType(void);
extern void _GetFocus(void);
extern void _GetFullPathNameA(void);
extern void _GetFullPathNameW(void);
extern void _GetKeyNameTextA(void);
extern void _GetKeyNameTextW(void);
extern void _GetKeyboardLayoutNameA(void);
extern void _GetKeyboardState(void);
extern void _GetLastActivePopup(void);
extern void _GetLogicalDrives(void);
extern void _GetLogicalProcessorInformation(void);
extern void _GetMessageA(void);
extern void _GetMessageTime(void);
extern void _GetMessageW(void);
extern void _GetModuleFileNameExA(void);
extern void _GetModuleFileNameW(void);
extern void _GetModuleHandleExA(void);
extern void _GetModuleHandleExW(void);
extern void _GetModuleHandleW(void);
extern void _GetModuleInformation(void);
extern void _GetNativeSystemInfo(void);
extern void _GetOEMCP(void);
extern void _GetPriorityClass(void);
extern void _GetProcessHeap(void);
extern void _GetProcessId(void);
extern void _GetProcessMemoryInfo(void);
extern void _GetProcessTimes(void);
extern void _GetRawInputBuffer(void);
extern void _GetRawInputDeviceInfoA(void);
extern void _GetRawInputDeviceList(void);
extern void _GetStdHandle(void);
extern void _GetStringTypeW(void);
extern void _GetSysColor(void);
extern void _GetSystemDefaultLCID(void);
extern void _GetSystemDefaultLangID(void);
extern void _GetSystemDirectoryA(void);
extern void _GetSystemDirectoryW(void);
extern void _GetSystemFirmwareTable(void);
extern void _GetSystemMenu(void);
extern void _GetSystemTime(void);
extern void _GetSystemTimeAsFileTime(void);
extern void _GetTempFileNameA(void);
extern void _GetTempPathA(void);
extern void _GetTextExtentPoint32A(void);
extern void _GetThreadContext(void);
extern void _GetThreadGroupAffinity(void);
extern void _GetThreadTimes(void);
extern void _GetTickCount(void);
extern void _GetTickCount64(void);
extern void _GetTimeZoneInformation(void);
extern void _GetUserDefaultLCID(void);
extern void _GetUserDefaultLangID(void);
extern void _GetUserDefaultLocaleName(void);
extern void _GetUserNameA(void);
extern void _GetVersionExA(void);
extern void _GetVolumeInformationA(void);
extern void _GetWindowLongPtrW(void);
extern void _GetWindowLongW(void);
extern void _GetWindowPlacement(void);
extern void _GetWindowTextA(void);
extern void _GetWindowThreadProcessId(void);
extern void _GetWindowsDirectoryA(void);
extern void _GlobalAlloc(void);
extern void _GlobalFree(void);
extern void _GlobalLock(void);
extern void _GlobalSize(void);
extern void _GlobalUnlock(void);
extern void _HeapAlloc(void);
extern void _HeapCreate(void);
extern void _HeapDestroy(void);
extern void _HeapFree(void);
extern void _HeapReAlloc(void);
extern void _HeapSize(void);
extern void _ImmAssociateContext(void);
extern void _ImmAssociateContextEx(void);
extern void _ImmNotifyIME(void);
extern void _InitializeConditionVariable(void);
extern void _InitializeCriticalSection(void);
extern void _InitializeCriticalSectionEx(void);
extern void _InitializeSRWLock(void);
extern void _IntersectRect(void);
extern void _InvalidateRect(void);
extern void _IsClipboardFormatAvailable(void);
extern void _IsDialogMessageA(void);
extern void _IsIconic(void);
extern void _IsProcessorFeaturePresent(void);
extern void _IsRectEmpty(void);
extern void _IsValidCodePage(void);
extern void _IsWindowEnabled(void);
extern void _IsWindowVisible(void);
extern void _IsZoomed(void);
extern void _LoadCursorW(void);
extern void _LoadIconW(void);
extern void _LoadImageA(void);
extern void _LoadLibraryExA(void);
extern void _LoadLibraryW(void);
extern void _LoadStringA(void);
extern void _LoadStringW(void);
extern void _LocalAlloc(void);
extern void _LocalFileTimeToFileTime(void);
extern void _LocalFree(void);
extern void _LocalLock(void);
extern void _LocalUnlock(void);
extern void _LookupPrivilegeValueA(void);
extern void _MapVirtualKeyExA(void);
extern void _MessageBeep(void);
extern void _MonitorFromRect(void);
extern void _MonitorFromWindow(void);
extern void _MoveFileA(void);
extern void _MoveFileExA(void);
extern void _MoveFileW(void);
extern void _MoveWindow(void);
extern void _MulDiv(void);
extern void _OBJC_CLASS_$_BPAccountBridge(void);
extern void _OBJC_CLASS_$_BPAccountPanel(void);
extern void _OBJC_CLASS_$_BPAccountSession(void);
extern void _OBJC_CLASS_$_CMDisplaySettings(void);
extern void _OBJC_CLASS_$_CMListController(void);
extern void _OBJC_CLASS_$_CMNavController(void);
extern void _OBJC_CLASS_$_CMOverlaySurface(void);
extern void _OBJC_CLASS_$_CMPageController(void);
extern void _OBJC_CLASS_$_CMRow(void);
extern void _OBJC_CLASS_$_CMSection(void);
extern void _OBJC_CLASS_$_CMSideCell(void);
extern void _OBJC_CLASS_$_CMTrainerController(void);
extern void _OBJC_CLASS_$_CMTrainerGrip(void);
extern void _OBJC_CLASS_$_CRPanel(void);
extern void _OBJC_CLASS_$_CRShield(void);
extern void _OBJC_CLASS_$_MPBootLogoView(void);
extern void _OBJC_CLASS_$_MPHudBar(void);
extern void _OBJC_CLASS_$_MPHudPanel(void);
extern void _OBJC_CLASS_$_MPLFreeNote(void);
extern void _OBJC_CLASS_$_MPLMessage(void);
extern void _OBJC_CLASS_$_MPLModeCard(void);
extern void _OBJC_CLASS_$_MPLPlayButton(void);
extern void _OBJC_CLASS_$_MPLSetting(void);
extern void _OBJC_CLASS_$_MPLStepper(void);
extern void _OBJC_CLASS_$_MPLTile(void);
extern void _OBJC_CLASS_$_MPLToast(void);
extern void _OBJC_CLASS_$_MPLToggle(void);
extern void _OBJC_CLASS_$_MPLXmlTree(void);
extern void _OBJC_CLASS_$_MPLauncherConfig(void);
extern void _OBJC_CLASS_$_MPLauncherViewController(void);
extern void _OBJC_CLASS_$_MPMovie(void);
extern void _OBJC_CLASS_$_MPPadFocus(void);
extern void _OBJC_CLASS_$_MPPadPoller(void);
extern void _OBJC_CLASS_$_MPRumbleChannel(void);
extern void _OBJC_CLASS_$_MacwinAppDelegate(void);
extern void _OBJC_CLASS_$_MacwinSceneDelegate(void);
extern void _OBJC_CLASS_$_MacwinTicker(void);
extern void _OBJC_CLASS_$_MacwinView(void);
extern void _OBJC_CLASS_$_MacwinViewController(void);
extern void _OBJC_CLASS_$_PlReader(void);
extern void _OBJC_CLASS_$_TCButton(void);
extern void _OBJC_CLASS_$_TCChatController(void);
extern void _OBJC_CLASS_$_TCChatPeek(void);
extern void _OBJC_CLASS_$_TCKeypad(void);
extern void _OBJC_CLASS_$_TCOverlay(void);
extern void _OBJC_CLASS_$_TCTouch(void);
extern void _OBJC_IVAR_$_MPLXmlTree.open(void);
extern void _OBJC_IVAR_$_MPLXmlTree.root(void);
extern void _OBJC_IVAR_$_MPMovie._achannels(void);
extern void _OBJC_IVAR_$_MPMovie._aended(void);
extern void _OBJC_IVAR_$_MPMovie._alock(void);
extern void _OBJC_IVAR_$_MPMovie._aoffset(void);
extern void _OBJC_IVAR_$_MPMovie._aout(void);
extern void _OBJC_IVAR_$_MPMovie._apending(void);
extern void _OBJC_IVAR_$_MPMovie._arate(void);
extern void _OBJC_IVAR_$_MPMovie._areader(void);
extern void _OBJC_IVAR_$_MPMovie._asset(void);
extern void _OBJC_IVAR_$_MPMovie._astart(void);
extern void _OBJC_IVAR_$_MPMovie._audio(void);
extern void _OBJC_IVAR_$_MPMovie._fps(void);
extern void _OBJC_IVAR_$_MPMovie._frames(void);
extern void _OBJC_IVAR_$_MPMovie._height(void);
extern void _OBJC_IVAR_$_MPMovie._video(void);
extern void _OBJC_IVAR_$_MPMovie._vnext(void);
extern void _OBJC_IVAR_$_MPMovie._vout(void);
extern void _OBJC_IVAR_$_MPMovie._vreader(void);
extern void _OBJC_IVAR_$_MPMovie._width(void);
extern void _OBJC_IVAR_$_MPPadPoller._drainUntil(void);
extern void _OBJC_IVAR_$_MPPadPoller._held(void);
extern void _OBJC_IVAR_$_MPPadPoller._link(void);
extern void _OBJC_IVAR_$_MPPadPoller._repeatAt(void);
extern void _OBJC_IVAR_$_MPPadPoller._resync(void);
extern void _OBJC_IVAR_$_MPPadPoller._targets(void);
extern void _OBJC_IVAR_$_PlReader._open(void);
extern void _OBJC_IVAR_$_PlReader._root(void);
extern void _OBJC_METACLASS_$_BPAccountBridge(void);
extern void _OBJC_METACLASS_$_BPAccountPanel(void);
extern void _OBJC_METACLASS_$_BPAccountSession(void);
extern void _OBJC_METACLASS_$_CMDisplaySettings(void);
extern void _OBJC_METACLASS_$_CMListController(void);
extern void _OBJC_METACLASS_$_CMNavController(void);
extern void _OBJC_METACLASS_$_CMOverlaySurface(void);
extern void _OBJC_METACLASS_$_CMPageController(void);
extern void _OBJC_METACLASS_$_CMRow(void);
extern void _OBJC_METACLASS_$_CMSection(void);
extern void _OBJC_METACLASS_$_CMSideCell(void);
extern void _OBJC_METACLASS_$_CMTrainerController(void);
extern void _OBJC_METACLASS_$_CMTrainerGrip(void);
extern void _OBJC_METACLASS_$_CRPanel(void);
extern void _OBJC_METACLASS_$_CRShield(void);
extern void _OBJC_METACLASS_$_MPBootLogoView(void);
extern void _OBJC_METACLASS_$_MPHudBar(void);
extern void _OBJC_METACLASS_$_MPHudPanel(void);
extern void _OBJC_METACLASS_$_MPLFreeNote(void);
extern void _OBJC_METACLASS_$_MPLMessage(void);
extern void _OBJC_METACLASS_$_MPLModeCard(void);
extern void _OBJC_METACLASS_$_MPLPlayButton(void);
extern void _OBJC_METACLASS_$_MPLSetting(void);
extern void _OBJC_METACLASS_$_MPLStepper(void);
extern void _OBJC_METACLASS_$_MPLTile(void);
extern void _OBJC_METACLASS_$_MPLToast(void);
extern void _OBJC_METACLASS_$_MPLToggle(void);
extern void _OBJC_METACLASS_$_MPLXmlTree(void);
extern void _OBJC_METACLASS_$_MPLauncherConfig(void);
extern void _OBJC_METACLASS_$_MPLauncherViewController(void);
extern void _OBJC_METACLASS_$_MPMovie(void);
extern void _OBJC_METACLASS_$_MPPadFocus(void);
extern void _OBJC_METACLASS_$_MPPadPoller(void);
extern void _OBJC_METACLASS_$_MPRumbleChannel(void);
extern void _OBJC_METACLASS_$_MacwinAppDelegate(void);
extern void _OBJC_METACLASS_$_MacwinSceneDelegate(void);
extern void _OBJC_METACLASS_$_MacwinTicker(void);
extern void _OBJC_METACLASS_$_MacwinView(void);
extern void _OBJC_METACLASS_$_MacwinViewController(void);
extern void _OBJC_METACLASS_$_PlReader(void);
extern void _OBJC_METACLASS_$_TCButton(void);
extern void _OBJC_METACLASS_$_TCChatController(void);
extern void _OBJC_METACLASS_$_TCChatPeek(void);
extern void _OBJC_METACLASS_$_TCKeypad(void);
extern void _OBJC_METACLASS_$_TCOverlay(void);
extern void _OBJC_METACLASS_$_TCTouch(void);
extern void _OffsetRect(void);
extern void _OpenClipboard(void);
extern void _OpenEventA(void);
extern void _OpenMutexA(void);
extern void _OpenProcessToken(void);
extern void _OpenThread(void);
extern void _OutputDebugStringW(void);
extern void _PeekMessageA(void);
extern void _PeekNamedPipe(void);
extern void _PostMessageW(void);
extern void _PostQuitMessage(void);
extern void _PostThreadMessageA(void);
extern void _PtInRect(void);
extern void _PulseEvent(void);
extern void _ReadConsoleW(void);
extern void _ReadFileEx(void);
extern void _RedrawWindow(void);
extern void _RegCreateKeyExA(void);
extern void _RegDeleteValueA(void);
extern void _RegEnumKeyA(void);
extern void _RegGetValueA(void);
extern void _RegOpenKeyA(void);
extern void _RegOpenKeyExW(void);
extern void _RegQueryValueExW(void);
extern void _RegSetValueExA(void);
extern void _RegisterClassA(void);
extern void _RegisterClassExA(void);
extern void _RegisterClassExW(void);
extern void _ReleaseSRWLockExclusive(void);
extern void _ReleaseSRWLockShared(void);
extern void _RemoveDirectoryA(void);
extern void _RemoveVectoredExceptionHandler(void);
extern void _ReplaceFileA(void);
extern void _ResetEvent(void);
extern void _RpcStringFreeA(void);
extern void _RtlCaptureStackBackTrace(void);
extern void _SHGetKnownFolderPath(void);
extern void _ScreenToClient(void);
extern void _SelectObject(void);
extern void _SendMessageA(void);
extern void _SetActiveWindow(void);
extern void _SetBkColor(void);
extern void _SetBkMode(void);
extern void _SetClipboardData(void);
extern void _SetConsoleMode(void);
extern void _SetConsoleTextAttribute(void);
extern void _SetConsoleTitleA(void);
extern void _SetCriticalSectionSpinCount(void);
extern void _SetCurrentDirectoryA(void);
extern void _SetCurrentDirectoryW(void);
extern void _SetCursor(void);
extern void _SetFileAttributesA(void);
extern void _SetFilePointer(void);
extern void _SetForegroundWindow(void);
extern void _SetHandleInformation(void);
extern void _SetLastError(void);
extern void _SetParent(void);
extern void _SetPriorityClass(void);
extern void _SetProcessAffinityMask(void);
extern void _SetProcessPriorityBoost(void);
extern void _SetRectEmpty(void);
extern void _SetStdHandle(void);
extern void _SetTextColor(void);
extern void _SetThreadAffinityMask(void);
extern void _SetThreadDescription(void);
extern void _SetThreadGroupAffinity(void);
extern void _SetThreadIdealProcessor(void);
extern void _SetUnhandledExceptionFilter(void);
extern void _SetWindowLongA(void);
extern void _SetWindowLongPtrW(void);
extern void _SetWindowLongW(void);
extern void _SetWindowPlacement(void);
extern void _SetWindowTextA(void);
extern void _SetWindowTextW(void);
extern void _SetWindowsHookExW(void);
extern void _ShellExecuteW(void);
extern void _SignalObjectAndWait(void);
extern void _SleepConditionVariableCS(void);
extern void _SleepConditionVariableSRW(void);
extern void _SleepEx(void);
extern void _StringFromGUID2(void);
extern void _SuspendThread(void);
extern void _SwitchToThread(void);
extern void _SysAllocString(void);
extern void _SysFreeString(void);
extern void _SysStringLen(void);
extern void _SystemTimeToFileTime(void);
extern void _SystemTimeToTzSpecificLocalTime(void);
extern void _TerminateProcess(void);
extern void _TerminateThread(void);
extern void _TextOutA(void);
extern void _Thread32First(void);
extern void _Thread32Next(void);
extern void _TlsAlloc(void);
extern void _TlsFree(void);
extern void _TlsGetValue(void);
extern void _TlsSetValue(void);
extern void _ToUnicode(void);
extern void _ToUnicodeEx(void);
extern void _TryAcquireSRWLockExclusive(void);
extern void _TryAcquireSRWLockShared(void);
extern void _UnhandledExceptionFilter(void);
extern void _UnregisterClassA(void);
extern void _UnregisterClassW(void);
extern void _UuidCreate(void);
extern void _UuidToStringA(void);
extern void _ValidateRect(void);
extern void _VariantClear(void);
extern void _VariantInit(void);
extern void _VerQueryValueW(void);
extern void _VirtualAllocEx(void);
extern void _VirtualLock(void);
extern void _VirtualUnlock(void);
extern void _WSASetLastError(void);
extern void _WaitForMultipleObjectsEx(void);
extern void _WaitForSingleObjectEx(void);
extern void _WaitMessage(void);
extern void _WakeAllConditionVariable(void);
extern void _WakeConditionVariable(void);
extern void _WinHelpA(void);
extern void _WriteConsoleA(void);
extern void _WriteConsoleW(void);
extern void _XInputEnable(void);
extern void _XInputGetBatteryInformation(void);
extern void _XInputGetCapabilities(void);
extern void _XInputGetKeystroke(void);
extern void __Z10heist_listv(void);
extern void __Z10p2p_invitev(void);
extern void __Z11MPPadInject11MPPadButton(void);
extern void __Z11MPPadSymbol11MPPadButton(void);
extern void __Z12online_countii(void);
extern void __Z12p2p_join_logv(void);
extern void __Z12p2p_new_codev(void);
extern void __Z12p2p_shutdownv(void);
extern void __Z13bootlogo_showPv(void);
extern void __Z13online_browseb(void);
extern void __Z13online_listedv(void);
extern void __Z13online_nearbyv(void);
extern void __Z13online_serverv(void);
extern void __Z14MPPadSetActionP6UIViewU13block_pointerFvvE(void);
extern void __Z14cheatmenu_pagei(void);
extern void __Z14modhost_loadedv(void);
extern void __Z14modhost_repackv(void);
extern void __Z14online_appareli(void);
extern void __Z14online_commandPKc(void);
extern void __Z14online_outfitsv(void);
extern void __Z14p2p_invite_forb(void);
extern void __Z14p2p_mod_actionyjj(void);
extern void __Z14p2p_set_serverRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_(void);
extern void __Z14p2p_whole_utf8RKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE(void);
extern void __Z15hudpanel_createP6UIViewP7CALayer(void);
extern void __Z15launcher_wantedP24UISceneConnectionOptions(void);
extern void __Z15online_fit_nameP8NSString(void);
extern void __Z15online_passwordv(void);
extern void __Z15online_utf8_fitPKcm(void);
extern void __Z15p2p_mod_membersv(void);
extern void __Z15p2p_pretty_codeRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE(void);
extern void __Z15p2p_read_targetPKc(void);
extern void __Z15p2p_server_roomv(void);
extern void __Z15p2p_server_viewv(void);
extern void __Z15p2p_set_listingbiRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_S7_S7_(void);
extern void __Z15p2p_target_codeRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE(void);
extern void __Z15voice_set_rangei(void);
extern void __Z16launcher_presentP16UIViewControllerU13block_pointerFvvE(void);
extern void __Z16modhost_mods_tapmP11objc_object(void);
extern void __Z16online_send_chatPKcy(void);
extern void __Z16p2p_game_sessionRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEbS7_S7_b(void);
extern void __Z16voice_talk_resetv(void);
extern void __Z17cheatmenu_presentP6UIView(void);
extern void __Z17online_in_sessionv(void);
extern void __Z17online_job_statusv(void);
extern void __Z17online_set_listedb(void);
extern void __Z17online_set_serverRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE(void);
extern void __Z17online_utf8_cleanRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE(void);
extern void __Z17p2p_server_targetRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE(void);
extern void __Z17voice_audio_mutexv(void);
extern void __Z18hudpanel_map_framev(void);
extern void __Z18modhost_mods_countv(void);
extern void __Z18modhost_mods_labelm(void);
extern void __Z18online_creator_getP17MacportOnlineCharPb(void);
extern void __Z18online_creator_setPK17MacportOnlineChar(void);
extern void __Z18online_work_statusv(void);
extern void __Z18p2p_mod_generationv(void);
extern void __Z18p2p_resume_networkv(void);
extern void __Z18p2p_server_weaponsv(void);
extern void __Z18voice_capture_stopP9VoiceRing(void);
extern void __Z18voice_push_to_talkb(void);
extern void __Z19modhost_pack_folderv(void);
extern void __Z19online_colour_countb(void);
extern void __Z19online_creator_viewif(void);
extern void __Z19online_profile_namev(void);
extern void __Z19online_session_codeb(void);
extern void __Z19online_session_infov(void);
extern void __Z19online_set_passwordRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE(void);
extern void __Z19p2p_current_sessionPb(void);
extern void __Z19p2p_friend_presenceRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEyPS5_(void);
extern void __Z19p2p_server_sessionsv(void);
extern void __Z19p2p_set_friend_keysRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEyRKNS_6vectorI13P2pFriendKeysNS3_IS9_EEEE(void);
extern void __Z19voice_capture_startP9VoiceRingd(void);
extern void __Z19voice_playback_stopP9VoiceRing(void);
extern void __Z19voice_set_talk_modei(void);
extern void __Z20heist_write_examplesv(void);
extern void __Z20modhost_trainer_makem(void);
extern void __Z20online_chat_snapshotm(void);
extern void __Z20online_creator_panelf(void);
extern void __Z20online_overlay_counti(void);
extern void __Z20online_remove_outfitm(void);
extern void __Z20online_remove_serverRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE(void);
extern void __Z20online_saved_serversv(void);
extern void __Z20online_session_parsePNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEPbPNS_6vectorI12OnlinePlayerNS3_IS9_EEEE(void);
extern void __Z20online_texture_counti(void);
extern void __Z20p2p_friend_can_shareRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE(void);
extern void __Z20voice_playback_startP9VoiceRingd(void);
extern void __Z20voice_talk_mode_namei(void);
extern void __Z21modhost_trainer_countv(void);
extern void __Z21modhost_trainer_titlem(void);
extern void __Z21online_chat_unchangedyy(void);
extern void __Z21online_creator_finishb(void);
extern void __Z21online_current_invitev(void);
extern void __Z21online_extract_invitePKc(void);
extern void __Z21online_invite_messagev(void);
extern void __Z21online_mods_signaturev(void);
extern void __Z22cheatmenu_present_pageP6UIViewi(void);
extern void __Z22modhost_trainer_symbolm(void);
extern void __Z22online_launch_freemodePKcb(void);
extern void __Z22online_server_passwordv(void);
extern void __Z22online_set_name_colouri(void);
extern void __Z22online_weapons_allowedv(void);
extern void __Z23launcher_apply_verticalv(void);
extern void __Z23launcher_present_resumeP16UIViewControllerU13block_pointerFvvES2_(void);
extern void __Z23online_character_femalev(void);
extern void __Z23online_creator_at_startb(void);
extern void __Z23online_name_colour_namei(void);
extern void __Z23online_set_creator_hookPFvbE(void);
extern void __Z23p2p_set_server_passwordRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE(void);
extern void __Z24modhost_gtav_pack_folderv(void);
extern void __Z24online_change_model_rulebjb(void);
extern void __Z24online_set_join_passwordRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE(void);
extern void __Z24online_weapons_in_effectPi(void);
extern void __Z25online_set_mods_signaturePKc(void);
extern void __Z26online_set_server_passwordRKNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE(void);
extern void __Z26online_set_weapons_allowedj(void);
extern void __Z27online_joined_with_passwordv(void);
extern void __Z30online_disable_session_weaponsb(void);
extern void __Z8MPPadPopPU22objcproto11MPPadTarget11objc_object(void);
extern void __Z8p2p_viewv(void);
extern void __Z9MPPadPushPU22objcproto11MPPadTarget11objc_object(void);
extern void __ZN10compat_etc13bcn_bc7_blockEPKhPh(void);
extern void __ZN10compat_etc14etc_encode_eacEPKsPhi(void);
extern void __ZN10compat_etc14etc_encode_rgbEPKhPhb(void);
extern void __ZN10compat_etc15EncodeBcTextureEPKhiPhjjjjb(void);
extern void __ZN10compat_etc17EncodeBgraTextureEPKhjPhjjjjbb(void);
extern void __ZN10compat_etc17etc_can_transcodeEi(void);
extern void __ZN10compat_etc19etc_transcode_imageEPKhmPhmjji(void);
extern void __ZN10compat_etc24etc_account_preconvertedEjj(void);
extern void __ZN6compat10KeyFromMacEt(void);
extern void __ZN6compat10MakeHandleEPNS_7KObjectE(void);
extern void __ZN6compat10WaitUnlockEv(void);
extern void __ZN6compat10g_rawMouseE(void);
extern void __ZN6compat11DataMissingEv(void);
extern void __ZN6compat11DikSnapshotEPh(void);
extern void __ZN6compat11MouseButtonEib(void);
extern void __ZN6compat11MouseMotionEiii(void);
extern void __ZN6compat11SetCapsLockEb(void);
extern void __ZN6compat11WakeWaitersEPNS_9KWaitableE(void);
extern void __ZN6compat11utf8_decodeEPKhmPj(void);
extern void __ZN6compat11utf8_encodeEjPc(void);
extern void __ZN6compat11utf8_repairEPKcm(void);
extern void __ZN6compat13CheckOct18FixERKNSt3__112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEPNS0_6vectorIS6_NS4_IS6_EEEE(void);
extern void __ZN6compat13FetchRawInputEPv(void);
extern void __ZN6compat13StoreRawInputERK11tagRAWINPUT(void);
extern void __ZN6compat13g_rawKeyboardE(void);
extern void __ZN6compat14ErrorFromErrnoEi(void);
extern void __ZN6compat14ExecutablePathEv(void);
extern void __ZN6compat14ReleaseAllKeysEj(void);
extern void __ZN6compat15CurrentThreadIdEv(void);
extern void __ZN6compat16ApplyDataPatchesERKNSt3__112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_PFviiPKcE(void);
extern void __ZN6compat21utf16_to_utf8_boundedEPKDsPcmPS1_(void);
extern void __ZN6compat21utf8_to_utf16_boundedEPKcPDsmPS1_(void);
extern void __ZN6compat5NowMsEv(void);
extern void __ZN6compat6AddRefEPNS_7KObjectE(void);
extern void __ZN6compat6VkDownEj(void);
extern void __ZN6compat7DataDirEv(void);
extern void __ZN6compat7DikReadERjPNS_8DikEventEPjb(void);
extern void __ZN6compat7DikToVkEj(void);
extern void __ZN6compat7MapPathEPKc(void);
extern void __ZN6compat7MapPathEPKw(void);
extern void __ZN6compat7ReleaseEPNS_7KObjectE(void);
extern void __ZN6compat7VkToDikEj(void);
extern void __ZN6compat7to_utf8EPKDsm(void);
extern void __ZN6compat8KeyEventERKNS_7KeyInfoEbj(void);
extern void __ZN6compat8WaitLockEv(void);
extern void __ZN6compat8to_utf16EPKcm(void);
extern void __ZN6compat9GetObjectEPv(void);
extern void __ZN6compat9InitPathsEv(void);
extern void __ZN6compat9MouseTakeEPiS0_S0_Ph(void);
extern void __ZN6compat9VkToggledEj(void);
extern void __ZNSt3__119piecewise_constructE(void);
extern void __ZZN14oiv_xml_detail5parseERKNSt3__112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEENUlPvPKhSB_SB_E_8__invokeES9_SB_SB_SB_(void);
extern void __snwprintf(void);
extern void __vsnwprintf(void);
extern void _blackport_bind_online_account(void);
extern void _blackport_character_paths_ready(void);
extern void _blackport_replace_account_contacts(void);
extern void _c_dfDIJoystick(void);
extern void _c_dfDIMouse(void);
extern void _compat_AudioCategoryRefresh(void);
extern void _compat_GameResponsive(void);
extern void _compat_GetClientSize(void);
extern void _compat_GetCurrentDisplayMode(void);
extern void _compat_GetDisplayModes(void);
extern void _compat_GetNSView(void);
extern void _compat_GetPortraitDisplayModes(void);
extern void _compat_L10nChoice(void);
extern void _compat_L10nChoose(void);
extern void _compat_L10nFolder(void);
extern void _compat_L10nInUse(void);
extern void _compat_L10nInstall(void);
extern void _compat_L10nLanguages(void);
extern void _compat_L10nPrepareFolder(void);
extern void _compat_L10nShowsChinese(void);
extern void _compat_LogDir(void);
extern void _compat_MapZoomAdd(void);
extern void _compat_MediaPosition(void);
extern void _compat_ModAddon(void);
extern void _compat_OnlineDeviceSecret(void);
extern void _compat_OnlineFriendInSession(void);
extern void _compat_OnlineSendChat(void);
extern void _compat_PortraitScreenSize(void);
extern void _compat_RaiseFatal(void);
extern void _compat_SessionSpawnAllowed(void);
extern void _compat_SessionSpawnStatus(void);
extern void _compat_SetOnlineFreemode(void);
extern void _compat_SetOnlineMode(void);
extern void _compat_Stance(void);
extern void _compat_StanceTap(void);
extern void _compat_TestKeysQueue(void);
extern void _compat_TierBudgets(void);
extern void _compat_TouchHasArrows(void);
extern void _compat_TrainerQueueCommand(void);
extern void _compat_fopen_utf8(void);
extern void _compat_post_device_change(void);
extern void _fgetwc(void);
extern void _fputwc(void);
extern void _fputws(void);
extern void _fwprintf(void);
extern void _g_compatMemoryReport(void);
extern void _getwc(void);
extern void _getwchar(void);
extern void _kVoiceRanges(void);
extern void _lstrcatA(void);
extern void _lstrcmpA(void);
extern void _lstrcmpiA(void);
extern void _lstrcpynA(void);
extern void _lstrlenW(void);
extern void _macpad_get(void);
extern void _macpad_init(void);
extern void _macpad_rumble(void);
extern void _macport_audio_needs_resume(void);
extern void _macport_audio_resume(void);
extern void _macwin_activate(void);
extern void _macwin_app_suspended(void);
extern void _macwin_boot_logo(void);
extern void _macwin_build_label(void);
extern void _macwin_clipboard_get(void);
extern void _macwin_clipboard_set(void);
extern void _macwin_create(void);
extern void _macwin_cursor_lock(void);
extern void _macwin_cursor_pos(void);
extern void _macwin_cursor_show(void);
extern void _macwin_cursor_warp(void);
extern void _macwin_destroy(void);
extern void _macwin_get_client_rect(void);
extern void _macwin_init(void);
extern void _macwin_is_key(void);
extern void _macwin_is_main_thread(void);
extern void _macwin_is_minimized(void);
extern void _macwin_message_box(void);
extern void _macwin_metal_layer(void);
extern void _macwin_open_url(void);
extern void _macwin_pixel_scale(void);
extern void _macwin_poll(void);
extern void _macwin_power_detail(void);
extern void _macwin_power_sample(void);
extern void _macwin_power_text(void);
extern void _macwin_quit_requested_reset(void);
extern void _macwin_run_app(void);
extern void _macwin_screen_count(void);
extern void _macwin_screen_info(void);
extern void _macwin_screen_pixels(void);
extern void _macwin_set_client_rect(void);
extern void _macwin_set_frame_rate_limit(void);
extern void _macwin_set_overlay(void);
extern void _macwin_set_status(void);
extern void _macwin_set_style(void);
extern void _macwin_set_talkers(void);
extern void _macwin_set_title(void);
extern void _macwin_show(void);
extern void _macwin_thermal_cached(void);
extern void _macwin_thermal_name(void);
extern void _macwin_thread_cpu(void);
extern void _macwin_title_height(void);
extern void _macwin_touch_key(void);
extern void _macwin_touch_mouse(void);
extern void _macwin_view(void);
extern void _macwin_wake(void);
extern void _mbrtowc(void);
extern void _mbsrtowcs(void);
extern void _mbtowc(void);
extern void _modhost_key(void);
extern void _padfocus_holds_pad(void);
extern void _putwc(void);
extern void _putwchar(void);
extern void _swprintf(void);
extern void _swscanf(void);
extern void _touchpad_attach(void);
extern void _touchpad_edit_from_launcher(void);
extern void _touchpad_get(void);
extern void _touchpad_host_view(void);
extern void _touchpad_import_layout(void);
extern void _touchpad_in_pause_menu(void);
extern void _touchpad_open_trainer(void);
extern void _touchpad_set_controller_present(void);
extern void _touchpad_set_keyboard_in_use(void);
extern void _touchpad_set_portrait(void);
extern void _touchpad_set_suspended(void);
extern void _touchpad_share_layout(void);
extern void _uikit_minimap_moved(void);
extern void _ungetwc(void);
extern void _vfwprintf(void);
extern void _vswscanf(void);
extern void _vwprintf(void);
extern void _wcrtomb(void);
extern void _wcscat(void);
extern void _wcschr(void);
extern void _wcscoll(void);
extern void _wcscspn(void);
extern void _wcsdup(void);
extern void _wcslcat(void);
extern void _wcslcpy(void);
extern void _wcsncasecmp(void);
extern void _wcsncat(void);
extern void _wcsncmp(void);
extern void _wcsnlen(void);
extern void _wcspbrk(void);
extern void _wcsrtombs(void);
extern void _wcsspn(void);
extern void _wcstod(void);
extern void _wcstof(void);
extern void _wcstoimax(void);
extern void _wcstol(void);
extern void _wcstold(void);
extern void _wcstoll(void);
extern void _wcstoul(void);
extern void _wcstoull(void);
extern void _wcstoumax(void);
extern void _wcsxfrm(void);
extern void _wctomb(void);
extern void _wmemchr(void);
extern void _wmemcmp(void);
extern void _wmemcpy(void);
extern void _wmemmove(void);
extern void _wmemset(void);
extern void _wprintf(void);
extern void _wsprintfA(void);
extern void _wvsprintfA(void);

/* ===== 界面侧 dlsym 全名表 ===== */
_compat_AdmitMultiplayer
_compat_AppMemoryLimitMB
_compat_ArmExitTrace
_compat_ArtOk
_compat_ArtOk_block_invoke
_compat_AudioCategoryRefresh
_compat_BeginScriptGameplay
_compat_BootLogo
_compat_BootLogoProgress
_compat_BootLogoProgress_block_invoke
_compat_BootLogo_block_invoke
_compat_BootLogo_block_invoke_2
_compat_CancelFreemodeFriendJoin
_compat_ClearFreemodeJoinTarget
_compat_ControllerConnected
_compat_CpuCount
_compat_DetailedLog
_compat_DisplayMaxFps
_compat_DumpAllThreads
_compat_FallbackGlyph
_compat_FallbackOutline
_compat_FnLine
_compat_FnOk
_compat_FnPart
_compat_FnSealedIn
_compat_GameResponsive
_compat_GameTextAsk
_compat_GameTextAsk_block_invoke
_compat_GameTextAsk_block_invoke_2
_compat_GameTextClose
_compat_GameTextClose_block_invoke
_compat_GameTextResult
_compat_GetClientSize
_compat_GetCurrentDisplayMode
_compat_GetDisplayModes
_compat_GetMetalLayer
_compat_GetNSView
_compat_GetPortraitDisplayModes
_compat_GetSessionModelRules
_compat_GpuHasMeshShaders
_compat_HangReport
_compat_HeistLoad
_compat_HitchStacks
_compat_JobParse
_compat_JobSetStatus
_compat_L10nChoice
_compat_L10nChoose
_compat_L10nFolder
_compat_L10nGame
_compat_L10nInUse
_compat_L10nInstall
_compat_L10nInstall_block_invoke
_compat_L10nLanguages
_compat_L10nPrepareFolder
_compat_L10nShowsChinese
_compat_LogDir
_compat_LowPowerMode
_compat_MapPlacements
_compat_MapZoomAdd
_compat_MapZoomTake
_compat_MediaClose
_compat_MediaOpen
_compat_MediaPosition
_compat_MediaRead
_compat_MediaSeek
_compat_MemoryCaps
_compat_MemoryTier
_compat_ModAddon
_compat_ModGameplayAddon
_compat_ModNative
_compat_MovieClose
_compat_MovieDecode
_compat_MovieOpen
_compat_MovieReadAudio
_compat_MovieSeekAudio
_compat_NativeMetal
_compat_OnlineAskJoinPassword
_compat_OnlineAskJoinPassword_block_invoke
_compat_OnlineAskJoinPassword_block_invoke_2
_compat_OnlineAskJoinPassword_block_invoke_3
_compat_OnlineAskJoinPassword_block_invoke_4
_compat_OnlineCreatorAtStart
_compat_OnlineCreatorDone
_compat_OnlineCreatorOpen
_compat_OnlineCreatorOpen_block_invoke
_compat_OnlineCreatorTake
_compat_OnlineCreatorView
_compat_OnlineDeviceSecret
_compat_OnlineFreemode
_compat_OnlineFreemodeJoinTarget
_compat_OnlineFriendGrant
_compat_OnlineFriendInSession
_compat_OnlineFriendPresence
_compat_OnlineFriendReceive
_compat_OnlineFriendsGeneration
_compat_OnlineHostProof
_compat_OnlineInheritWeaponRules
_compat_OnlineJoinProof
_compat_OnlineJoinTarget
_compat_OnlineLoadCash
_compat_OnlineLoadCharacter
_compat_OnlineLoadWeapons
_compat_OnlineMode
_compat_OnlineNameColour
_compat_OnlineNameGeneration
_compat_OnlineProfile
_compat_OnlinePublicAddress
_compat_OnlinePublicAddress_block_invoke
_compat_OnlineReadFriends
_compat_OnlineRecordChat
_compat_OnlineSaveCash
_compat_OnlineSaveCharacter
_compat_OnlineSaveFriend
_compat_OnlineSaveOutfit
_compat_OnlineSaveWeapons
_compat_OnlineSendChat
_compat_OnlineServerPlayerId
_compat_OnlineServerSpawn
_compat_OnlineServerTools
_compat_OnlineServerWeather
_compat_OnlineSetApparel
_compat_OnlineSetCounts
_compat_OnlineSetName
_compat_OnlineSetSessionInfo
_compat_OnlineSetTextures
_compat_OnlineSetWorkStatus
_compat_OnlineTakeChat
_compat_OnlineTakeCommand
_compat_OnlineTrainerRestricted
_compat_OnlineWeaponRules
_compat_OnlineWeaponRulesInEffect
_compat_OnlineWorkAddRound
_compat_OnlineWorkRounds
_compat_P2pActive
_compat_P2pAttach
_compat_P2pDetach
_compat_P2pJoin
_compat_P2pJoinNote
_compat_P2pJoinStatus
_compat_P2pLeave
_compat_P2pRoomTarget
_compat_P2pSend
_compat_P2pVirtualIp
_compat_PendingFreemodeFriend
_compat_PortraitFullscreen
_compat_PortraitMode
_compat_PortraitScreenSize
_compat_PortraitScreenSize_block_invoke
_compat_RaiseFatal
_compat_RecheckOnlineFriendPresence
_compat_ResolveFreemodeFriendJoin
_compat_ReturnToLauncher
_compat_ReturnToLauncher_block_invoke
_compat_ReturnToLauncher_block_invoke_2
_compat_RunMainEventLoop
_compat_ScreenShapedMode
_compat_ScriptGameplayAllowed
_compat_ScriptsOwnProcess
_compat_SessionModelRole
_compat_SessionSpawnAllowed
_compat_SessionSpawnStatus
_compat_SetCrashContext
_compat_SetFatalMessage
_compat_SetFrameRateLimit
_compat_SetHudAbility
_compat_SetHudAbility_block_invoke
_compat_SetHudMinimap
_compat_SetHudMinimap_block_invoke
_compat_SetHudPanel
_compat_SetHudPanel_block_invoke
_compat_SetMemoryReport
_compat_SetOnlineFreemode
_compat_SetOnlineMode
_compat_SetOverlayText
_compat_SetSessionWeaponCatalog
_compat_SetStance
_compat_SetTouchContext
_compat_SetTouchContext_block_invoke
_compat_SetTouchFeatures
_compat_SetTouchFeatures_block_invoke
_compat_SetTouchPointerRect
_compat_SetTouchPointerRect_block_invoke
_compat_SetTouchPrompts
_compat_SetTouchPrompts_block_invoke
_compat_SetTouchSoftKey
_compat_SetTouchSoftKey_block_invoke
_compat_SetTouchStickTargets
_compat_SetTouchStickTargets_block_invoke
_compat_SetTrainerClothes
_compat_SetTrainerGuards
_compat_SetTrainerInteriors
_compat_SetTrainerPeds
_compat_SetTrainerVehicleMods
_compat_SetTrainerVehicles
_compat_SetTrainerWeapon
_compat_StageFreemodeFriendJoin
_compat_Stance
_compat_StanceTake
_compat_StanceTap
_compat_StatsInWorld
_compat_TakeCheat
_compat_TakeFreemodeHostRequest
_compat_TakeScreenshotRequest
_compat_TakeTrainerCommand
_compat_TestKeysQueue
_compat_TestMouseButtons
_compat_ThermalState
_compat_TierBudgets
_compat_TouchControlsShown
_compat_TouchHasArrows
_compat_TouchLookTake
_compat_TouchScrollTake
_compat_TouchSetRadioStation
_compat_TouchSetRadioStation_block_invoke
_compat_TouchZoomTake
_compat_TrainerOpenPage
_compat_TrainerOpenPage_block_invoke
_compat_TrainerQueueCommand
_compat_TrainerSavePlace
_compat_TrainerSavePlace_block_invoke
_compat_TrainerToggles
_compat_UpdateSessionSpawnAccess
_compat_UpdateSessionTrainerAccess
_compat_Uptime
_compat_VoiceMicGeneration
_compat_VoiceMicMode
_compat_VoiceMicOn
_compat_VoicePushToTalk
_compat_VoiceRange
_compat_VoiceTalkMode
_compat_VoiceTalkToggle
_compat_VoiceTalkers
_compat_fopen_utf8
_compat_post_device_change
