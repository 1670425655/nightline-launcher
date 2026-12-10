// ObjC 类元数据转储（从 Frameworks__libgtacompat.dylib 解析）
// 共 46 个类

@interface MPBootLogoView
    id __logo; // offset 8
    id __spinner; // offset 16
    id __track; // offset 24
    id __fill; // offset 32
    @"CATextLayer" __line; // offset 40
    id __target; // offset 48
    id __pictureSize; // offset 56

- (void)initWithFrame:; // @48@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16
- (void)layoutSubviews; // v16@0:8
- (void)hitTest:withEvent:; // @40@0:8{CGPoint=dd}16@32
- (void)restSize; // {CGSize=dd}16@0:8
- (void)placeLogo; // v16@0:8
- (void)crawlFor:; // d24@0:8d16
- (void)glideTo:; // v24@0:8d16
- (void)logo; // @16@0:8
- (void)setLogo:; // v24@0:8@16
- (void)spinner; // @16@0:8
- (void)setSpinner:; // v24@0:8@16
- (void)track; // @16@0:8
- (void)setTrack:; // v24@0:8@16
- (void)fill; // @16@0:8
- (void)setFill:; // v24@0:8@16
- (void)line; // @16@0:8
- (void)setLine:; // v24@0:8@16
- (void)pictureSize; // {CGSize=dd}16@0:8
- (void)setPictureSize:; // v32@0:8{CGSize=dd}16
- (void)target; // d16@0:8
- (void)setTarget:; // v24@0:8d16
- (void).cxx_destruct; // v16@0:8
@end

@interface CMRow
    i __kind; // offset 8
    i __page; // offset 12
    @"NSString" __title; // offset 16
    @"NSString" __detail; // offset 24
    @"NSString" __code; // offset 32
    @"NSString" __symbol; // offset 40
    @"NSString" __find; // offset 48
    Q __bit; // offset 56

- (void)title; // @16@0:8
- (void)setTitle:; // v24@0:8@16
- (void)detail; // @16@0:8
- (void)setDetail:; // v24@0:8@16
- (void)code; // @16@0:8
- (void)setCode:; // v24@0:8@16
- (void)symbol; // @16@0:8
- (void)setSymbol:; // v24@0:8@16
- (void)find; // @16@0:8
- (void)setFind:; // v24@0:8@16
- (void)kind; // i16@0:8
- (void)setKind:; // v20@0:8i16
- (void)bit; // Q16@0:8
- (void)setBit:; // v24@0:8Q16
- (void)page; // i16@0:8
- (void)setPage:; // v20@0:8i16
- (void).cxx_destruct; // v16@0:8
@end

@interface CMSection
    id __counted; // offset 8
    @"NSString" __name; // offset 16
    @"NSString" __footer; // offset 24
    "NSArray" __rows; // offset 32

- (void)header; // @16@0:8
- (void)name; // @16@0:8
- (void)setName:; // v24@0:8@16
- (void)footer; // @16@0:8
- (void)setFooter:; // v24@0:8@16
- (void)rows; // @16@0:8
- (void)setRows:; // v24@0:8@16
- (void)counted; // B16@0:8
- (void)setCounted:; // v20@0:8B16
- (void).cxx_destruct; // v16@0:8
@end

@interface CMDisplaySettings
- (void)viewDidLoad; // v16@0:8
- (void)adaptivePresentationStyleForPresentationController:traitCollection:; // q32@0:8@16@24
- (void)adaptivePresentationStyleForPresentationController:; // q24@0:8@16
- (void)opacityChanged:; // v24@0:8@16
- (void)accentChanged:; // v24@0:8@16
@end

@interface CMNavController
- (void)viewDidLoad; // v16@0:8
- (void)viewDidAppear:; // v20@0:8B16
- (void)viewDidDisappear:; // v20@0:8B16
- (void)padPressed:; // v24@0:8q16
@end

@interface CMListController
    i __page; // offset 8
    id __dataTimer; // offset 16
    Q __spawnRevision; // offset 24
    i __spawnStatus; // offset 32
    @"NSIndexPath" __padPath; // offset 40
    "NSArray" __all; // offset 48
    "NSArray" __shown; // offset 56
    @"NSString" __chip; // offset 64

- (void)navigationItem; // @16@0:8
- (void)refilter; // v16@0:8
- (void)chipNames; // @16@0:8
- (void)setChip:; // v24@0:8@16
- (void)page; // i16@0:8
- (void)scrollKey; // @16@0:8
- (void)saveScroll; // v16@0:8
- (void)restoreScroll; // v16@0:8
- (void)viewWillDisappear:; // v20@0:8B16
- (void)initWithPage:; // @20@0:8i16
- (void)viewDidLoad; // v16@0:8
- (void)rowAt:; // @24@0:8@16
- (void)viewWillAppear:; // v20@0:8B16
- (void)showDisplaySettings:; // v24@0:8@16
- (void)done; // v16@0:8
- (void)updateSearchResultsForSearchController:; // v24@0:8@16
- (void)viewDidAppear:; // v20@0:8B16
- (void)padStyle:at:; // v32@0:8@16@24
- (void)padMoveTo:; // v24@0:8@16
- (void)padStep:; // v24@0:8q16
- (void)padPressed:; // v24@0:8q16
- (void)toggleFavouriteAt:; // v24@0:8@16
- (void)tableView:trailingSwipeActionsConfigurationForRowAtIndexPath:; // @32@0:8@16@24
- (void)numberOfSectionsInTableView:; // q24@0:8@16
- (void)tableView:numberOfRowsInSection:; // q32@0:8@16q24
- (void)tableView:titleForHeaderInSection:; // @32@0:8@16q24
- (void)tableView:titleForFooterInSection:; // @32@0:8@16q24
- (void)tableView:willDisplayHeaderView:forSection:; // v40@0:8@16@24q32
- (void)tableView:willDisplayFooterView:forSection:; // v40@0:8@16@24q32
- (void)tableView:cellForRowAtIndexPath:; // @32@0:8@16@24
- (void)toggled:; // v24@0:8@16
- (void)tableView:didSelectRowAtIndexPath:; // v32@0:8@16@24
- (void)chip; // @16@0:8
- (void).cxx_destruct; // v16@0:8
@end

@interface CMPageController
    @"UIScrollView" __bar; // offset 8
    "NSArray" __names; // offset 16
    @"NSMutableArray" __buttons; // offset 24
    id __chosen; // offset 32
    @"CMListController" __list; // offset 40

- (void)initWithPage:; // @20@0:8i16
- (void)viewDidLoad; // v16@0:8
- (void)viewDidLayoutSubviews; // v16@0:8
- (void)chipsChanged; // v16@0:8
- (void)styleChips; // v16@0:8
- (void)stepChip:; // B20@0:8i16
- (void)rememberChip; // v16@0:8
- (void)list; // @16@0:8
- (void).cxx_destruct; // v16@0:8
@end

@interface CMOverlaySurface
- (void)hitTest:withEvent:; // @40@0:8{CGPoint=dd}16@32
@end

@interface CMSideCell
    id __stackedCaption; // offset 8
    @"UIImageView" __glyph; // offset 16
    id __caption; // offset 24

- (void)initWithStyle:reuseIdentifier:; // @32@0:8q16@24
- (void)layoutSubviews; // v16@0:8
- (void)glyph; // @16@0:8
- (void)setGlyph:; // v24@0:8@16
- (void)caption; // @16@0:8
- (void)setCaption:; // v24@0:8@16
- (void)stackedCaption; // B16@0:8
- (void)setStackedCaption:; // v20@0:8B16
- (void).cxx_destruct; // v16@0:8
@end

@interface CMTrainerGrip
    @"UIView" __coordinateView; // offset 8
    @? __step; // offset 16
    @? __track; // offset 24

- (void)report:phase:; // v32@0:8@16q24
- (void)touchesBegan:withEvent:; // v32@0:8@16@24
- (void)touchesMoved:withEvent:; // v32@0:8@16@24
- (void)touchesEnded:withEvent:; // v32@0:8@16@24
- (void)touchesCancelled:withEvent:; // v32@0:8@16@24
- (void)accessibilityIncrement; // v16@0:8
- (void)accessibilityDecrement; // v16@0:8
- (void)pointInside:withEvent:; // B40@0:8{CGPoint=dd}16@32
- (void)drawRect:; // v48@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16
- (void)coordinateView; // @16@0:8
- (void)setCoordinateView:; // v24@0:8@16
- (void)step; // @?16@0:8
- (void)setStep:; // v24@0:8@?16
- (void)track; // @?16@0:8
- (void)setTrack:; // v24@0:8@?16
- (void).cxx_destruct; // v16@0:8
@end

@interface CMTrainerController
    @"UITableView" __side; // offset 8
    "CMNavController" __nav; // offset 16
    "NSArray" __categories; // offset 24
    id __displayedRestricted; // offset 32
    id __accessTimer; // offset 40
    q __selected; // offset 48
    @"UIButton" __moveHandle; // offset 56
    {CGPoint="x"d"y"d} __dragStart; // offset 64
    4@"CMTrainerGrip"] __grips; // offset 80
    4{CGPoint="x"d"y"d}] __gripOffsets; // offset 112
    id __activeCorners; // offset 176
    id __moving; // offset 180
    id __didLayoutSide; // offset 181
    id __wasNarrow; // offset 182
    CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}} __editFrame; // offset 184
    CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}} __editSpace; // offset 216
    @"UIButton" __layoutSettings; // offset 248
    @"UIView" __canvas; // offset 256
    i __openPage; // offset 264
    @"UIView" __content; // offset 272

- (void)initWithPage:; // @20@0:8i16
- (void)loadView; // v16@0:8
- (void)showDisplaySettings:; // v24@0:8@16
- (void)viewDidLoad; // v16@0:8
- (void)viewWillAppear:; // v20@0:8B16
- (void)dealloc; // v16@0:8
- (void)movableSpace; // {CGRect={CGPoint=dd}{CGSize=dd}}16@0:8
- (void)rememberFrame:inSpace:; // v80@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16{CGRect={CGPoint=dd}{CGSize=dd}}48
- (void)stepCorner:delta:; // v28@0:8I16d20
- (void)resizeCorner:phase:point:; // v44@0:8I16q20{CGPoint=dd}28
- (void)contentRect; // {CGRect={CGPoint=dd}{CGSize=dd}}16@0:8
- (void)dragMenu:; // v24@0:8@16
- (void)displayChanged; // v16@0:8
- (void)setDressing:page:; // v24@0:8B16i20
- (void)closeTrainer; // v16@0:8
- (void)narrow; // B16@0:8
- (void)viewDidLayoutSubviews; // v16@0:8
- (void)tableView:numberOfRowsInSection:; // q32@0:8@16q24
- (void)tableView:cellForRowAtIndexPath:; // @32@0:8@16@24
- (void)tableView:didSelectRowAtIndexPath:; // v32@0:8@16@24
- (void)showCategory:; // v24@0:8q16
- (void)refreshSessionAccess; // v16@0:8
- (void)stepCategory:; // v20@0:8i16
- (void).cxx_destruct; // v16@0:8
@end

@interface CRShield
    {CGPoint="x"d"y"d} __last; // offset 8

- (void)touchesBegan:withEvent:; // v32@0:8@16@24
- (void)touchesMoved:withEvent:; // v32@0:8@16@24
@end

@interface CRPanel
    MacportOnlineChar="valid"i"female"i"name"[32c]"mother"i"father"i"resemblance"f"skinTone"f"features"[20f]"eyeColour"i"hairColour"i"hairHighlight"i"overlays"[13{MacportOnlineOverlay="index"i"opacity"f"colour"i"colour2"i}]"comps"[12{MacportOnlineItem="dlc"I"index"i"texture"i"palette"i}]"props"[9{MacportOnlineItem="dlc"I"index"i"texture"i"palette"i}]"x"f"y"f"z"f"heading"f} __c; // offset 8
    id __first; // offset 716
    {vector<CRPage, std::allocator<CRPage>>="__begin_"^{CRPage}"__end_"^{CRPage}""{?="__cap_"^{CRPage}}} __pages; // offset 720
    q __page; // offset 744
    q __view; // offset 752
    id __kicker; // offset 760
    id __title; // offset 768
    "NSArray" __tabs; // offset 776
    "NSArray" __views; // offset 784
    @"UIButton" __turnL; // offset 792
    @"UIButton" __turnR; // offset 800
    @"UIButton" __random; // offset 808
    @"UIButton" __cancel; // offset 816
    @"UIButton" __save; // offset 824
    @"UIScrollView" __scroll; // offset 832
    id __name; // offset 840
    CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}} __keyboard; // offset 848
    id __refresh; // offset 880
    @"NSMutableArray" __rows; // offset 888

- (void)pill:action:primary:; // @36@0:8@16:24B32
- (void)initWithFrame:; // @48@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16
- (void)reloadFromGame:; // v20@0:8B16
- (void)styleButtons; // v16@0:8
- (void)buildRows; // v16@0:8
- (void)layoutRows; // v16@0:8
- (void)refreshValues; // v16@0:8
- (void)changed; // v16@0:8
- (void)choiceElements:; // @24@0:8q16
- (void)pick:row:; // v28@0:8i16q20
- (void)stepTapped:; // v24@0:8@16
- (void)slid:; // v24@0:8@16
- (void)sexTapped:; // v24@0:8@16
- (void)tabTapped:; // v24@0:8@16
- (void)viewTapped:; // v24@0:8@16
- (void)turnLeft; // v16@0:8
- (void)turnRight; // v16@0:8
- (void)nameChanged; // v16@0:8
- (void)textFieldShouldReturn:; // B24@0:8@16
- (void)keyboardWillChange:; // v24@0:8@16
- (void)layoutName; // v16@0:8
- (void)randomize; // v16@0:8
- (void)close:; // v20@0:8B16
- (void)save; // v16@0:8
- (void)cancel; // v16@0:8
- (void)testPage:; // v24@0:8q16
- (void)testName; // @16@0:8
- (void)testStep:by:; // v28@0:8@16i24
- (void)testMenus; // @16@0:8
- (void)layoutSubviews; // v16@0:8
- (void).cxx_destruct; // v16@0:8
- (void).cxx_construct; // @16@0:8
@end

@interface MPHudBar
    @"UIImageView" __icon; // offset 8
    @"UIView" __track; // offset 16
    @"UIView" __fill; // offset 24
    id __value; // offset 32
    id __capacity; // offset 40

- (void)initWithSymbol:color:; // @32@0:8@16@24
- (void)setValue:; // v24@0:8d16
- (void)setCapacity:; // v24@0:8d16
- (void)layoutSubviews; // v16@0:8
- (void)value; // d16@0:8
- (void)capacity; // d16@0:8
- (void).cxx_destruct; // v16@0:8
@end

@interface MPHudPanel
    id __source; // offset 8
    @"UIView" __mapClip; // offset 16
    @"UIView" __mapWindow; // offset 24
    id __portal; // offset 32
    CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}} __map; // offset 40
    @"UIView" __stats; // offset 72
    id __clock; // offset 80
    id __weapon; // offset 88
    id __ammo; // offset 96
    "NSArray" __stars; // offset 104
    id __health; // offset 112
    id __armour; // offset 120
    id __ability; // offset 128
    id __flash; // offset 136
    id __player; // offset 137
    id __abilityActive; // offset 138
    i __abilityPercent; // offset 140

- (void)initWithFrame:source:; // @56@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16@48
- (void)layoutSubviews; // v16@0:8
- (void)mapFrame; // {CGRect={CGPoint=dd}{CGSize=dd}}16@0:8
- (void)setAbility:capacity:active:; // v28@0:8i16i20B24
- (void)placeMap; // v16@0:8
- (void)setMap:; // v48@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16
- (void)setHealth:armour:wanted:flash:hour:minute:weapon:clip:ammo:; // v56@0:8i16i20i24B28i32i36@40i48i52
- (void).cxx_destruct; // v16@0:8
@end

@interface MPLSetting
    id __toggle; // offset 8
    id __available; // offset 9
    id __slider; // offset 10
    i __store; // offset 12
    i __profileId; // offset 16
    f __base; // offset 20
    @"NSString" __key; // offset 24
    @"NSString" __title; // offset 32
    @"NSString" __detail; // offset 40
    @"NSString" __custom; // offset 48
    @"NSMutableArray" __labels; // offset 56
    @"NSMutableArray" __values; // offset 64
    q __index; // offset 72
    q __saved; // offset 80
    "NSArray" __alsoKeys; // offset 88
    @"NSString" __ceiling; // offset 96
    @? __lockedLabel; // offset 104

- (void)locked; // @16@0:8
- (void)value; // @16@0:8
- (void)label; // @16@0:8
- (void)dirty; // B16@0:8
- (void)find:; // q24@0:8@16
- (void)load:; // v24@0:8@16
- (void)choose:; // v24@0:8@16
- (void)key; // @16@0:8
- (void)setKey:; // v24@0:8@16
- (void)title; // @16@0:8
- (void)setTitle:; // v24@0:8@16
- (void)detail; // @16@0:8
- (void)setDetail:; // v24@0:8@16
- (void)custom; // @16@0:8
- (void)setCustom:; // v24@0:8@16
- (void)store; // i16@0:8
- (void)setStore:; // v20@0:8i16
- (void)labels; // @16@0:8
- (void)setLabels:; // v24@0:8@16
- (void)values; // @16@0:8
- (void)setValues:; // v24@0:8@16
- (void)index; // q16@0:8
- (void)setIndex:; // v24@0:8q16
- (void)saved; // q16@0:8
- (void)setSaved:; // v24@0:8q16
- (void)toggle; // B16@0:8
- (void)setToggle:; // v20@0:8B16
- (void)available; // B16@0:8
- (void)setAvailable:; // v20@0:8B16
- (void)alsoKeys; // @16@0:8
- (void)setAlsoKeys:; // v24@0:8@16
- (void)profileId; // i16@0:8
- (void)setProfileId:; // v20@0:8i16
- (void)slider; // B16@0:8
- (void)setSlider:; // v20@0:8B16
- (void)base; // f16@0:8
- (void)setBase:; // v20@0:8f16
- (void)ceiling; // @16@0:8
- (void)setCeiling:; // v24@0:8@16
- (void)lockedLabel; // @?16@0:8
- (void)setLockedLabel:; // v24@0:8@?16
- (void).cxx_destruct; // v16@0:8
@end

@interface MPLauncherConfig
    id __hasXml; // offset 8
    id __hasProfile; // offset 9
    "NSArray" __all; // offset 16
    @"NSDictionary" __byKey; // offset 24
    "NSArray" __categories; // offset 32

- (void)init; // @16@0:8
- (void)objectForKeyedSubscript:; // @24@0:8@16
- (void)load; // v16@0:8
- (void)anyDirty; // B16@0:8
- (void)revert; // v16@0:8
- (void)graphicsSettings; // @16@0:8
- (void)graphicsExport; // @16@0:8
- (void)graphicsImport:summary:; // @32@0:8@16^@24
- (void)saveWithBenchmark:; // @20@0:8B16
- (void)all; // @16@0:8
- (void)setAll:; // v24@0:8@16
- (void)byKey; // @16@0:8
- (void)setByKey:; // v24@0:8@16
- (void)categories; // @16@0:8
- (void)setCategories:; // v24@0:8@16
- (void)hasXml; // B16@0:8
- (void)setHasXml:; // v20@0:8B16
- (void)hasProfile; // B16@0:8
- (void)setHasProfile:; // v20@0:8B16
- (void).cxx_destruct; // v16@0:8
@end

@interface MPLToggle
    @"UIView" __track; // offset 8
    @"UIView" __knob; // offset 16
    id __on; // offset 24

- (void)initWithFrame:; // @48@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16
- (void)setOn:; // v20@0:8B16
- (void)setEnabled:; // v20@0:8B16
- (void)flip; // v16@0:8
- (void)isAccessibilityElement; // B16@0:8
- (void)accessibilityTraits; // Q16@0:8
- (void)on; // B16@0:8
- (void).cxx_destruct; // v16@0:8
@end

@interface MPLStepper
    @"UIButton" __left; // offset 8
    @"UIButton" __right; // offset 16
    id __value; // offset 24
    @"MPLSetting" __setting; // offset 32
    @? __changed; // offset 40

- (void)initWithFrame:; // @48@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16
- (void)padIsFocusUnit; // B16@0:8
- (void)step:; // v24@0:8q16
- (void)back; // v16@0:8
- (void)forward; // v16@0:8
- (void)refresh; // v16@0:8
- (void)setting; // @16@0:8
- (void)setSetting:; // v24@0:8@16
- (void)changed; // @?16@0:8
- (void)setChanged:; // v24@0:8@?16
- (void).cxx_destruct; // v16@0:8
@end

@interface MPLTile
    @"UIImageView" __art; // offset 8
    id __caption; // offset 16
    id __badge; // offset 24
    id __activeBadge; // offset 32
    id __artSize; // offset 40
    id __active; // offset 56
    @"NSDictionary" __preset; // offset 64

- (void)initWithPreset:; // @24@0:8@16
- (void)layoutSubviews; // v16@0:8
- (void)setActive:; // v20@0:8B16
- (void)setHighlighted:; // v20@0:8B16
- (void)preset; // @16@0:8
- (void)setPreset:; // v24@0:8@16
- (void)active; // B16@0:8
- (void).cxx_destruct; // v16@0:8
@end

@interface MPLModeCard
    "NSArray" __crop; // offset 8
    @"UIImageView" __art; // offset 16
    id __caption; // offset 24
    id __badge; // offset 32
    id __artSize; // offset 40
    id __picked; // offset 56

- (void)initWithArt:title:; // @32@0:8@16@24
- (void)useArt:title:; // v32@0:8@16@24
- (void)layoutSubviews; // v16@0:8
- (void)setPicked:; // v20@0:8B16
- (void)setHighlighted:; // v20@0:8B16
- (void)picked; // B16@0:8
- (void).cxx_destruct; // v16@0:8
@end

@interface MPLPlayButton
    @"UIImageView" __face; // offset 8
    @"UIView" __shineClip; // offset 16
    "CAGradientLayer" __shine; // offset 24
    id __label; // offset 32
    @"UIActivityIndicatorView" __spinner; // offset 40
    id __faceSize; // offset 48
    id __dimmed; // offset 64

- (void)initWithFrame:; // @48@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16
- (void)faceImage:pressed:; // @36@0:8{CGSize=dd}16B32
- (void)layoutSubviews; // v16@0:8
- (void)startShine; // v16@0:8
- (void)setTitle:symbol:busy:; // v36@0:8@16@24B32
- (void)setHighlighted:; // v20@0:8B16
- (void)setDimmed:; // v20@0:8B16
- (void)setEnabled:; // v20@0:8B16
- (void)dimmed; // B16@0:8
- (void).cxx_destruct; // v16@0:8
@end

@interface MPLToast
    @"UIImageView" __icon; // offset 8
    id __title; // offset 16
    id __body; // offset 24
    id __more; // offset 32
    @"NSString" __fullBody; // offset 40
    @"UIButton" __close; // offset 48
    id __percent; // offset 56
    id __step; // offset 64
    id __detail; // offset 72
    @"UIView" __track; // offset 80
    @"UIView" __fill; // offset 88
    "CAGradientLayer" __shine; // offset 96
    id __at; // offset 104
    id __shineWidth; // offset 112
    Q __generation; // offset 120
    id __sticky; // offset 128
    id __shown; // offset 129
    @? __onOpen; // offset 136

- (void)initWithFrame:; // @48@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16
- (void)bodyOverflows; // B16@0:8
- (void)layoutSubviews; // v16@0:8
- (void)layoutFill; // v16@0:8
- (void)startShine; // v16@0:8
- (void)offscreen; // {CGAffineTransform=dddddd}16@0:8
- (void)slideIn; // v16@0:8
- (void)setProgressShown:; // v20@0:8B16
- (void)showTitle:body:sticky:; // v36@0:8@16@24B32
- (void)showProgress:title:step:detail:; // v48@0:8d16@24@32@40
- (void)hide; // v16@0:8
- (void)hideIfPassing; // v16@0:8
- (void)open; // v16@0:8
- (void)onOpen; // @?16@0:8
- (void)setOnOpen:; // v24@0:8@?16
- (void).cxx_destruct; // v16@0:8
@end

@interface MPLMessage
    @"UIView" __card; // offset 8
    @"UIImageView" __icon; // offset 16
    id __title; // offset 24
    @"UITextView" __text; // offset 32
    @"UIButton" __copy; // offset 40
    @"UIButton" __close; // offset 48
    @"NSString" __body; // offset 56

- (void)initWithFrame:; // @48@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16
- (void)layoutSubviews; // v16@0:8
- (void)tapped:; // v24@0:8@16
- (void)copyText; // v16@0:8
- (void)close; // v16@0:8
- (void)accessibilityPerformEscape; // B16@0:8
- (void)padPressed:; // v24@0:8q16
- (void).cxx_destruct; // v16@0:8
@end

@interface MPLXmlTree
    {XmlEl="tag"{basic_string<char, std::char_traits<char>, std::allocator<char>>=""{?="__rep_"(__rep="__s"{__short="__data_"[23c]"__size_"b7"__is_long_"b1}"__l"{__long="__data_"*"__size_"Q"__cap_"b63"__is_long_"b1})}}"text"{basic_string<char, std::char_traits<char>, std::allocator<char>>=""{?="__rep_"(__rep="__s"{__short="__data_"[23c]"__size_"b7"__is_long_"b1}"__l"{__long="__data_"*"__size_"Q"__cap_"b63"__is_long_"b1})}}"attrs"{vector<std::pair<std::string, std::string>, std::allocator<std::pair<std::string, std::string>>>="__begin_"^v"__end_"^v""{?="__cap_"^v}}"kids"{vector<XmlEl, std::allocator<XmlEl>>="__begin_"^{XmlEl}"__end_"^{XmlEl}""{?="__cap_"^{XmlEl}}}"oivXml"{basic_string<char, std::char_traits<char>, std::allocator<char>>=""{?="__rep_"(__rep="__s"{__short="__data_"[23c]"__size_"b7"__is_long_"b1}"__l"{__long="__data_"*"__size_"Q"__cap_"b63"__is_long_"b1})}}} _root; // offset 8
    id _open; // offset 128

- (void)parser:didStartElement:namespaceURI:qualifiedName:attributes:; // v56@0:8@16@24@32@40@48
- (void)parser:didEndElement:namespaceURI:qualifiedName:; // v48@0:8@16@24@32@40
- (void)parser:foundCharacters:; // v32@0:8@16@24
- (void)parser:foundCDATA:; // v32@0:8@16@24
- (void).cxx_destruct; // v16@0:8
- (void).cxx_construct; // @16@0:8
@end

@interface BPAccountSession
    @"NSString" __token; // offset 8
    id __session; // offset 16
    Q __epoch; // offset 24
    Q __contactsSerial; // offset 32
    id __contactsTimer; // offset 40
    @"NSDictionary" __profile; // offset 48

- (void)init; // @16@0:8
- (void)hasToken; // B16@0:8
- (void)URLSession:task:willPerformHTTPRedirection:newRequest:completionHandler:; // v56@0:8@16@24@32@40@?48
- (void)changed; // v16@0:8
- (void)forget; // v16@0:8
- (void)request:path:json:bearer:done:; // v56@0:8@16@24@32@40@?48
- (void)character:body:done:; // v40@0:8@16@24@?32
- (void)verify:; // v24@0:8@?16
- (void)pollAccountFriends; // v16@0:8
- (void)friends:username:done:; // v40@0:8@16@24@?32
- (void)send:values:result:; // v40@0:8@16@24@?32
- (void)profile; // @16@0:8
- (void).cxx_destruct; // v16@0:8
@end

@interface BPAccountBridge
    id __panel; // offset 8

- (void)userContentController:didReceiveScriptMessage:; // v32@0:8@16@24
- (void)panel; // @16@0:8
- (void)setPanel:; // v24@0:8@16
- (void).cxx_destruct; // v16@0:8
@end

@interface BPAccountPanel
    id __web; // offset 8
    @? __close; // offset 16
    @? __quit; // offset 24

- (void)initWithFrame:close:quit:; // @64@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16@?48@?56
- (void)webView:decidePolicyForNavigationAction:decisionHandler:; // v40@0:8@16@24@?32
- (void)userContentController:didReceiveScriptMessage:; // v32@0:8@16@24
- (void).cxx_destruct; // v16@0:8
@end

@interface MPLFreeNote
    @"UIView" __card; // offset 8
    id __title; // offset 16
    id __note; // offset 24
    id __page; // offset 32
    @"UIImageView" __mark; // offset 40
    @"UIButton" __open; // offset 48
    @"UIButton" __ok; // offset 56
    @"NSString" __link; // offset 64

- (void)initWithFrame:; // @48@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16
- (void)layoutSubviews; // v16@0:8
- (void)openPage; // v16@0:8
- (void)close; // v16@0:8
- (void)accessibilityPerformEscape; // B16@0:8
- (void)padPressed:; // v24@0:8q16
- (void).cxx_destruct; // v16@0:8
@end

@interface MPLauncherViewController
    @? __onPlay; // offset 8
    @"UIViewController" __host; // offset 16
    @"MPLauncherConfig" __config; // offset 24
    @"MPLauncherConfig" __configV; // offset 32
    @"MPLauncherConfig" __config6; // offset 40
    q __gameShown; // offset 48
    q __tab; // offset 56
    q __category; // offset 64
    id __launching; // offset 72
    id __sidebarOpen; // offset 73
    id __checkingAccount; // offset 74
    id __accountAppeared; // offset 75
    @"NSString" __launcherAccountId; // offset 80
    id __accountPanel; // offset 88
    @"UIButton" __accountButton; // offset 96
    id __heroSize; // offset 104
    @"UIImageView" __hero; // offset 120
    @"UIView" __heroDim; // offset 128
    @"UIView" __sidebar; // offset 136
    @"UIView" __gameBar; // offset 144
    @"UIImageView" __rstar; // offset 152
    @"UIImageView" __gameIcon; // offset 160
    @"UIImageView" __avatar; // offset 168
    id __gameTitle; // offset 176
    @"UIButton" __sidebarButton; // offset 184
    @"UIButton" __discordButton; // offset 192
    id __discordTitle; // offset 200
    @"UIButton" __githubButton; // offset 208
    id __githubTitle; // offset 216
    "NSArray" __tabs; // offset 224
    @"UIView" __games; // offset 232
    @"UIView" __data; // offset 240
    @"UIView" __settings; // offset 248
    @"UIView" __mods; // offset 256
    @"UIImageView" __logo; // offset 264
    @"MPLPlayButton" __play; // offset 272
    @"UIButton" __quitGame; // offset 280
    @"UIButton" __next; // offset 288
    @"UIScrollView" __tileScroll; // offset 296
    "NSArray" __tiles; // offset 304
    "NSArray" __categoryButtons; // offset 312
    id __settingsHeader; // offset 320
    id __panelTitle; // offset 328
    id __panelDetail; // offset 336
    @"UIButton" __undo; // offset 344
    @"UIButton" __shareSettings; // offset 352
    @"UIButton" __languageFolder; // offset 360
    @"UIButton" __gta6Folder; // offset 368
    q __pickPurpose; // offset 376
    @"UIScrollView" __rows; // offset 384
    @"UIView" __rowsContent; // offset 392
    id __dataTitle; // offset 400
    id __dataSubtitle; // offset 408
    @"UIButton" __files; // offset 416
    @"UIButton" __importSave; // offset 424
    @"UIButton" __savesBack; // offset 432
    @"UIScrollView" __cards; // offset 440
    @"UIView" __cardsContent; // offset 448
    @"NSDictionary" __scan; // offset 456
    id __showSaves; // offset 464
    id __modsTitle; // offset 472
    id __modsSubtitle; // offset 480
    @"UIButton" __modsFolder; // offset 488
    @"UIButton" __importMod; // offset 496
    @"NSMutableArray" __addonButtons; // offset 504
    @"UIView" __shLine; // offset 512
    @"UIButton" __modsBack; // offset 520
    id __showScriptHook; // offset 528
    @"UIScrollView" __modsScroll; // offset 536
    @"UIView" __modsContent; // offset 544
    @"UIScrollView" __modsTags; // offset 552
    @"NSString" __modsTag; // offset 560
    "MPLToast" __toast; // offset 568
    "MPLMessage" __message; // offset 576
    id __importing; // offset 584
    id __quietScan; // offset 585
    id __importTimer; // offset 592
    id __pad; // offset 600
    @"UIView" __online; // offset 608
    @"UIImageView" __onlineIcon; // offset 616
    @"UIImageView" __onlineLogo; // offset 624
    id __onlineTitle; // offset 632
    id __onlineWho; // offset 640
    id __onlineNote; // offset 648
    id __joinTitle; // offset 656
    id __joinStatus; // offset 664
    @"MPLPlayButton" __onlinePlay; // offset 672
    @"UIButton" __onlineEdit; // offset 680
    @"UIButton" __pasteInvite; // offset 688
    @"UIButton" __enterCode; // offset 696
    @"UIButton" __serverPicker; // offset 704
    @"UIButton" __realOnline; // offset 712
    "NSArray" __modeCards; // offset 720
    q __onlineMode; // offset 728
    @"UIView" __joinBox; // offset 736
    @"UIScrollView" __nearbyScroll; // offset 744
    @"UIButton" __friendsToggle; // offset 752
    id __showFriends; // offset 760
    id __refreshFriends; // offset 761
    LauncherFriends="rows"{vector<LauncherFriendRow, std::allocator<LauncherFriendRow>>="__begin_"^{LauncherFriendRow}"__end_"^{LauncherFriendRow}""{?="__cap_"^{LauncherFriendRow}}}"readable"B"m_generation"I} __friends; // offset 768

- (void)initWithPlay:host:; // @32@0:8@?16@24
- (void)textButton:font:color:kern:action:; // @56@0:8@16@24@32d40:48
- (void)viewDidLoad; // v16@0:8
- (void)prefersStatusBarHidden; // B16@0:8
- (void)viewDidAppear:; // v20@0:8B16
- (void)padPage; // @16@0:8
- (void)padFocusPreferred; // v16@0:8
- (void)padSelectTab:; // v24@0:8q16
- (void)padBack; // v16@0:8
- (void)padPressed:; // v24@0:8q16
- (void)padTick; // v16@0:8
- (void)padRelease; // v16@0:8
- (void)viewDidLayoutSubviews; // v16@0:8
- (void)toggleSidebar; // v16@0:8
- (void)openDiscord; // v16@0:8
- (void)openGithub; // v16@0:8
- (void)tabTapped:; // v24@0:8@16
- (void)showGames; // v16@0:8
- (void)showOnline; // v16@0:8
- (void)showFiveM; // v16@0:8
- (void)showGta6; // v16@0:8
- (void)showGame:; // v24@0:8q16
- (void)showData; // v16@0:8
- (void)showSettingsCategory:; // v24@0:8q16
- (void)selectTab:animated:; // v28@0:8q16B24
- (void)buildGames; // v16@0:8
- (void)gamePlaces:; // {MPLGamePlaces={CGRect={CGPoint=dd}{CGSize=dd}}{CGRect={CGPoint=dd}{CGSize=dd}}{CGRect={CGPoint=dd}{CGSize=dd}}ddd}32@0:8{CGSize=dd}16
- (void)layoutGames:safe:; // v64@0:8{CGSize=dd}16{UIEdgeInsets=dddd}32
- (void)scrollViewDidScroll:; // v24@0:8@16
- (void)nextTiles; // v16@0:8
- (void)nextTilesIn:tiles:; // v32@0:8@16@24
- (void)settingsLocked; // B16@0:8
- (void)tileTapped:; // v24@0:8@16
- (void)refreshPresets; // v16@0:8
- (void)playTapped; // v16@0:8
- (void)benchmarkTapped; // v16@0:8
- (void)quitTapped; // v16@0:8
- (void)accountProfileChanged:; // v24@0:8@16
- (void)showAccount; // v16@0:8
- (void)accountAppeared; // v16@0:8
- (void)prepareOnlineCharacter:benchmark:choice:; // v36@0:8@16B24q28
- (void)launch:; // v20@0:8B16
- (void)launchWithAccount:; // v20@0:8B16
- (void)setCityPresentation:; // v20@0:8B16
- (void)buildOnline; // v16@0:8
- (void)reloadOnline; // v16@0:8
- (void)resetJoinListShowingFriends:; // v20@0:8B16
- (void)toggleFriends; // v16@0:8
- (void)stageSelectedFriend; // B16@0:8
- (void)validateFriendJoin; // B16@0:8
- (void)friendTapped:; // v24@0:8@16
- (void)reloadNearby; // v16@0:8
- (void)modeTapped:; // v24@0:8@16
- (void)nearbyTapped:; // v24@0:8@16
- (void)pickInvite:label:; // v32@0:8r^v16@24
- (void)pasteInviteTapped; // v16@0:8
- (void)enterCodeTapped; // v16@0:8
- (void)codeTyped:password:; // v32@0:8@16@24
- (void)onlinePlayTapped; // v16@0:8
- (void)editCharacterTapped; // v16@0:8
- (void)realOnlineTapped; // v16@0:8
- (void)launchOnline:creator:; // v24@0:8i16B20
- (void)layoutOnline:safe:; // v64@0:8{CGSize=dd}16{UIEdgeInsets=dddd}32
- (void)buildGta6; // v16@0:8
- (void)reloadGta6; // v16@0:8
- (void)layoutGta6:safe:; // v64@0:8{CGSize=dd}16{UIEdgeInsets=dddd}32
- (void)gta6NextTiles; // v16@0:8
- (void)gta6PlayTapped; // v16@0:8
- (void)gta6Install; // v16@0:8
- (void)gta6Picked:; // v24@0:8@16
- (void)gta6OpenFolder; // v16@0:8
- (void)gta6RemoveTapped; // v16@0:8
- (void)gta6OptionToggled:; // v24@0:8@16
- (void)gta6ShowSettings; // v16@0:8
- (void)buildData; // v16@0:8
- (void)layoutData; // v16@0:8
- (void)card:value:lines:accent:; // @44@0:8@16@24@32B40
- (void)reloadData; // v16@0:8
- (void)openLogs; // v16@0:8
- (void)showSaves; // v16@0:8
- (void)hideSaves; // v16@0:8
- (void)reloadSaves; // v16@0:8
- (void)importSave; // v16@0:8
- (void)documentPicker:didPickDocumentsAtURLs:; // v32@0:8@16@24
- (void)pickSlotFor:rejected:; // v32@0:8@16@24
- (void)importPlan:rejected:; // v32@0:8@16@24
- (void)openFiles; // v16@0:8
- (void)scan; // v16@0:8
- (void)buildMods; // v16@0:8
- (void)modsTagTapped:; // v24@0:8@16
- (void)openModsFolder; // v16@0:8
- (void)importMod; // v16@0:8
- (void)importModsFrom:; // v24@0:8@16
- (void)setImporting:; // v20@0:8B16
- (void)importTick; // v16@0:8
- (void)modToggled:; // v24@0:8@16
- (void)modRemoveTapped:; // v24@0:8@16
- (void)modsSection:; // @24@0:8@16
- (void)installedRow:; // @24@0:8@16
- (void)catalogCard:; // @24@0:8@16
- (void)modRowTapped:; // v24@0:8@16
- (void)catalogCardTapped:; // v24@0:8@16
- (void)gestureRecognizer:shouldReceiveTouch:; // B32@0:8@16@24
- (void)reloadMods; // v16@0:8
- (void)layoutMods; // v16@0:8
- (void)addonButtonTapped:; // v24@0:8@16
- (void)scriptHookLine:; // @24@0:8@16
- (void)showScriptHook; // v16@0:8
- (void)hideScriptHook; // v16@0:8
- (void)reloadScriptHook:; // v24@0:8@16
- (void)scriptRow:detail:symbol:on:bin:; // @48@0:8@16@24@32B40B44
- (void)addonSwitchToggled:; // v24@0:8@16
- (void)scriptToggled:; // v24@0:8@16
- (void)scriptRemoveTapped:; // v24@0:8@16
- (void)buildSettings; // v16@0:8
- (void)categoryTapped:; // v24@0:8@16
- (void)undoTapped; // v16@0:8
- (void)layoutSettings; // v16@0:8
- (void)narrowScreen; // B16@0:8
- (void)reloadRows; // v16@0:8
- (void)msaaOffTapped; // v16@0:8
- (void)refreshServerRow; // v16@0:8
- (void)savedServersMenu; // @16@0:8
- (void)canChangeCommunityServer; // B16@0:8
- (void)removeSavedServer:; // v24@0:8@16
- (void)editServerTapped; // v16@0:8
- (void)serverTyped:; // v24@0:8@16
- (void)editServerPasswordTapped; // v16@0:8
- (void)serverPasswordTyped:; // v24@0:8@16
- (void)listedTapped; // v16@0:8
- (void)editPasswordTapped; // v16@0:8
- (void)micTapped; // v16@0:8
- (void)passwordTyped:; // v24@0:8@16
- (void)talkModePicked:; // v20@0:8i16
- (void)voiceRangePicked:; // v20@0:8i16
- (void)runServerTapped; // v16@0:8
- (void)openLanguageFolder; // v16@0:8
- (void)useLanguage:; // v24@0:8@16
- (void)importMusic; // v16@0:8
- (void)importMusicFrom:; // v24@0:8@16
- (void)openMusicFolder; // v16@0:8
- (void)exportGraphicsAsText:from:; // v28@0:8B16@20
- (void)importGraphicsFromClipboard:; // v20@0:8B16
- (void)importGraphicsData:; // v24@0:8@16
- (void)rowButton:; // @24@0:8@16
- (void)dropdownButton:; // @24@0:8@16
- (void)actionRow:detail:button:; // @40@0:8@16@24@32
- (void)editTouchControls; // v16@0:8
- (void)reloadTouchSettings; // v16@0:8
- (void)layoutRows; // v16@0:8
- (void)settingChanged; // v16@0:8
- (void)onQuit; // @?16@0:8
- (void)setOnQuit:; // v24@0:8@?16
- (void).cxx_destruct; // v16@0:8
- (void).cxx_construct; // @16@0:8
@end

@interface MPRumbleChannel
    id __controller; // offset 8
    id __running; // offset 9
    id __playing; // offset 10
    id __complained; // offset 11
    f __intensity; // offset 12
    f __sharpness; // offset 16
    "CHHapticEngine" __engine; // offset 24
    id __player; // offset 32
    id __quietSince; // offset 40
    id __retryAt; // offset 48

- (void)engine; // @16@0:8
- (void)setEngine:; // v24@0:8@16
- (void)player; // @16@0:8
- (void)setPlayer:; // v24@0:8@16
- (void)controller; // B16@0:8
- (void)setController:; // v20@0:8B16
- (void)running; // B16@0:8
- (void)setRunning:; // v20@0:8B16
- (void)playing; // B16@0:8
- (void)setPlaying:; // v20@0:8B16
- (void)complained; // B16@0:8
- (void)setComplained:; // v20@0:8B16
- (void)intensity; // f16@0:8
- (void)setIntensity:; // v20@0:8f16
- (void)sharpness; // f16@0:8
- (void)setSharpness:; // v20@0:8f16
- (void)quietSince; // d16@0:8
- (void)setQuietSince:; // v24@0:8d16
- (void)retryAt; // d16@0:8
- (void)setRetryAt:; // v24@0:8d16
- (void).cxx_destruct; // v16@0:8
@end

@interface MPMovie
    @"AVURLAsset" __asset; // offset 8
    @"AVAssetTrack" __video; // offset 16
    @"AVAssetTrack" __audio; // offset 24
    id __fps; // offset 32
    id __width; // offset 40
    id __height; // offset 44
    id __frames; // offset 48
    @"AVAssetReader" __vreader; // offset 56
    "AVAssetReaderTrackOutput" __vout; // offset 64
    id __vnext; // offset 72
    os_unfair_lock_s="_os_unfair_lock_opaque"I} __alock; // offset 76
    @"AVAssetReader" __areader; // offset 80
    "AVAssetReaderTrackOutput" __aout; // offset 88
    ^{opaqueCMSampleBuffer=} __apending; // offset 96
    Q __aoffset; // offset 104
    id __achannels; // offset 112
    id __arate; // offset 116
    id __astart; // offset 120
    id __aended; // offset 128

- (void)dealloc; // v16@0:8
- (void).cxx_destruct; // v16@0:8
@end

@interface MPPadPoller
    id __targets; // offset 8
    "CADisplayLink" __link; // offset 16
    id __held; // offset 24
    id __resync; // offset 28
    [4d] __repeatAt; // offset 32
    id __drainUntil; // offset 64

- (void)top; // @16@0:8
- (void)tick:; // v24@0:8@16
- (void)start; // v16@0:8
- (void)stop; // v16@0:8
- (void).cxx_destruct; // v16@0:8
@end

@interface MPPadFocus
    @"UIView" __root; // offset 8
    @"UIView" __focused; // offset 16
    @"UIView" __ring; // offset 24

- (void)initWithRoot:; // @24@0:8@16
- (void)focused; // @16@0:8
- (void)candidates; // @16@0:8
- (void)rectOf:; // {CGRect={CGPoint=dd}{CGSize=dd}}24@0:8@16
- (void)focus:; // v24@0:8@16
- (void)moveBy:; // B32@0:8{CGPoint=dd}16
- (void)activate; // v16@0:8
- (void)update; // v16@0:8
- (void)hide; // v16@0:8
- (void).cxx_destruct; // v16@0:8
@end

@interface PlReader
    id __root; // offset 8
    {vector<(anonymous namespace)::PlNode *, std::allocator<(anonymous namespace)::PlNode *>>="__begin_"^^{PlNode}"__end_"^^{PlNode}""{?="__cap_"^^{PlNode}}} __open; // offset 80

- (void)parser:didStartElement:namespaceURI:qualifiedName:attributes:; // v56@0:8@16@24@32@40@48
- (void)parser:didEndElement:namespaceURI:qualifiedName:; // v48@0:8@16@24@32@40
- (void)parser:foundCharacters:; // v32@0:8@16@24
- (void).cxx_destruct; // v16@0:8
- (void).cxx_construct; // @16@0:8
@end

@interface TCKeypad
    id __heading; // offset 8
    @"UIButton" __pin; // offset 16
    @"UIButton" __close; // offset 24
    @"UISegmentedControl" __pages; // offset 32
    @"NSMutableArray" __keys; // offset 40
    @"NSMutableArray" __footer; // offset 48
    @"NSMutableSet" __held; // offset 56
    id __pinned; // offset 64
    {CGPoint="x"d"y"d} __dragStart; // offset 72

- (void)button:action:; // @32@0:8@16:24
- (void)key:vk:; // @28@0:8@16i24
- (void)initWithFrame:; // @48@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16
- (void)dealloc; // v16@0:8
- (void)resignActive:; // v24@0:8@16
- (void)keyDown:; // v24@0:8@16
- (void)keyUp:; // v24@0:8@16
- (void)releaseKeys; // v16@0:8
- (void)close; // v16@0:8
- (void)pin; // v16@0:8
- (void)drag:; // v24@0:8@16
- (void)changePage; // v16@0:8
- (void)layoutSubviews; // v16@0:8
- (void).cxx_destruct; // v16@0:8
@end

@interface TCChatController
    @"UITableView" __list; // offset 8
    @"UIView" __composer; // offset 16
    id __message; // offset 24
    @"UIButton" __send; // offset 32
    id __empty; // offset 40
    @"NSLayoutConstraint" __composerBottom; // offset 48
    id __timer; // offset 56
    id __holdingInput; // offset 64
    Q __sessionRevision; // offset 72
    id __sessionActive; // offset 80
    {vector<blackport::ChatMessage, std::allocator<blackport::ChatMessage>>="__begin_"^{ChatMessage}"__end_"^{ChatMessage}""{?="__cap_"^{ChatMessage}}} __messages; // offset 88

- (void)viewDidLoad; // v16@0:8
- (void)viewWillAppear:; // v20@0:8B16
- (void)viewDidAppear:; // v20@0:8B16
- (void)viewWillDisappear:; // v20@0:8B16
- (void)releaseInput; // v16@0:8
- (void)viewDidDisappear:; // v20@0:8B16
- (void)dealloc; // v16@0:8
- (void)padPressed:; // v24@0:8q16
- (void)chatPrompt; // @16@0:8
- (void)keyboardChanged:; // v24@0:8@16
- (void)reloadHistory; // v16@0:8
- (void)updateSend; // v16@0:8
- (void)sendMessage; // v16@0:8
- (void)textFieldShouldReturn:; // B24@0:8@16
- (void)closeChat; // v16@0:8
- (void)tableView:numberOfRowsInSection:; // q32@0:8@16q24
- (void)tableView:cellForRowAtIndexPath:; // @32@0:8@16@24
- (void).cxx_destruct; // v16@0:8
- (void).cxx_construct; // @16@0:8
@end

@interface TCChatPeek
    Q __revision; // offset 8
    Q __lastMessage; // offset 16
    id __started; // offset 24

- (void)initWithFrame:textContainer:; // @56@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16@48
- (void)refreshMessages; // B16@0:8
- (void)dragBy:; // v24@0:8d16
@end

@interface TCButton
    id __captionLabel; // offset 8
    @"UIColor" __fill; // offset 16
    @"UIImageView" __icon; // offset 24
    @"UIImageView" __hideView; // offset 32
    id __label; // offset 40
    @"NSString" __symbolName; // offset 48
    id __pressed; // offset 56
    id __latched; // offset 57
    id __prompted; // offset 58
    id __control; // offset 60
    i __hideMark; // offset 64
    id __def; // offset 72
    @"NSString" __caption; // offset 80
    @"NSString" __inlineLabel; // offset 88
    id __restAlpha; // offset 96

- (void)initWithSize:control:symbol:glyph:label:badge:; // @56@0:8d16{TCControl=SCc}24@28@36@44B52
- (void)accessibilityActivate; // B16@0:8
- (void)letLabelSpill:; // v24@0:8d16
- (void)setSymbol:label:; // v32@0:8@16@24
- (void)setLogo:; // v24@0:8@16
- (void)setHideMark:; // v20@0:8i16
- (void)setPressed:; // v20@0:8B16
- (void)setLatched:; // v20@0:8B16
- (void)setPrompted:; // v20@0:8B16
- (void)setRestAlpha:; // v24@0:8d16
- (void)updateLook; // v16@0:8
- (void)setCaption:; // v24@0:8@16
- (void)def; // r^{TCDef=***SCfffICffcII}16@0:8
- (void)setDef:; // v24@0:8r^{TCDef=***SCfffICffcII}16
- (void)control; // {TCControl=SCc}16@0:8
- (void)setControl:; // v20@0:8{TCControl=SCc}16
- (void)pressed; // B16@0:8
- (void)latched; // B16@0:8
- (void)prompted; // B16@0:8
- (void)caption; // @16@0:8
- (void)inlineLabel; // @16@0:8
- (void)setInlineLabel:; // v24@0:8@16
- (void)restAlpha; // d16@0:8
- (void)hideMark; // i16@0:8
- (void).cxx_destruct; // v16@0:8
@end

@interface TCTouch
    id __trigger; // offset 8
    id __axis; // offset 9
    id __steering; // offset 10
    id __moved; // offset 11
    id __flickSpent; // offset 12
    id __lookHeld; // offset 13
    id __lookMoved; // offset 14
    id __shootLook; // offset 15
    id __cardsBusy; // offset 16
    id __buttons; // offset 18
    id __cardsPress; // offset 20
    i __role; // offset 24
    i __cardsAt; // offset 28
    i __cardsWant; // offset 32
    i __keyVk; // offset 36
    "TCButton" __button; // offset 40
    id __startTime; // offset 48
    id __lastTime; // offset 56
    id __speedY; // offset 64
    id __speedX; // offset 72
    id __flickX; // offset 80
    {CGPoint="x"d"y"d} __start; // offset 88
    {CGPoint="x"d"y"d} __last; // offset 104

- (void)role; // i16@0:8
- (void)setRole:; // v20@0:8i16
- (void)button; // @16@0:8
- (void)setButton:; // v24@0:8@16
- (void)buttons; // S16@0:8
- (void)setButtons:; // v20@0:8S16
- (void)trigger; // C16@0:8
- (void)setTrigger:; // v20@0:8C16
- (void)axis; // c16@0:8
- (void)setAxis:; // v20@0:8c16
- (void)steering; // B16@0:8
- (void)setSteering:; // v20@0:8B16
- (void)moved; // B16@0:8
- (void)setMoved:; // v20@0:8B16
- (void)start; // {CGPoint=dd}16@0:8
- (void)setStart:; // v32@0:8{CGPoint=dd}16
- (void)last; // {CGPoint=dd}16@0:8
- (void)setLast:; // v32@0:8{CGPoint=dd}16
- (void)startTime; // d16@0:8
- (void)setStartTime:; // v24@0:8d16
- (void)lastTime; // d16@0:8
- (void)setLastTime:; // v24@0:8d16
- (void)speedY; // d16@0:8
- (void)setSpeedY:; // v24@0:8d16
- (void)speedX; // d16@0:8
- (void)setSpeedX:; // v24@0:8d16
- (void)flickX; // d16@0:8
- (void)setFlickX:; // v24@0:8d16
- (void)flickSpent; // B16@0:8
- (void)setFlickSpent:; // v20@0:8B16
- (void)lookHeld; // B16@0:8
- (void)setLookHeld:; // v20@0:8B16
- (void)lookMoved; // B16@0:8
- (void)setLookMoved:; // v20@0:8B16
- (void)shootLook; // B16@0:8
- (void)setShootLook:; // v20@0:8B16
- (void)cardsAt; // i16@0:8
- (void)setCardsAt:; // v20@0:8i16
- (void)cardsWant; // i16@0:8
- (void)setCardsWant:; // v20@0:8i16
- (void)cardsBusy; // B16@0:8
- (void)setCardsBusy:; // v20@0:8B16
- (void)keyVk; // i16@0:8
- (void)setKeyVk:; // v20@0:8i16
- (void)cardsPress; // S16@0:8
- (void)setCardsPress:; // v20@0:8S16
- (void).cxx_destruct; // v16@0:8
@end

@interface TCOverlay
    i __context; // offset 8
    i __shownContext; // offset 12
    id __features; // offset 16
    id __pinchDistance; // offset 24
    id __controller; // offset 32
    id __editing; // offset 33
    @"NSMutableArray" __buttons; // offset 40
    @"NSMutableArray" __promptButtons; // offset 48
    id __prompts; // offset 56
    {vector<std::pair<TCControl, NSString *>, std::allocator<std::pair<TCControl, NSString *>>>="__begin_"^v"__end_"^v""{?="__cap_"^v}} __gamePrompts; // offset 80
    {vector<std::pair<unsigned long long, double>, std::allocator<std::pair<unsigned long long, double>>>="__begin_"^v"__end_"^v""{?="__cap_"^v}} __promptedUntil; // offset 104
    @"NSMapTable" __touches; // offset 128
    @"NSMutableDictionary" __latched; // offset 136
    @"UIView" __stickBase; // offset 144
    @"UIView" __stickKnob; // offset 152
    @"UIView" __stickHint; // offset 160
    id __rightStickPrompt; // offset 168
    id __leftStickPrompt; // offset 169
    @"UIView" __rstickBase; // offset 176
    @"UIView" __rstickKnob; // offset 184
    @"UIView" __rstickHint; // offset 192
    id __leftHeld; // offset 200
    id __rightHeld; // offset 201
    {CGPoint="x"d"y"d} __leftHeldBase; // offset 208
    {CGPoint="x"d"y"d} __rightHeldBase; // offset 224
    {CGPoint="x"d"y"d} __leftHeldValue; // offset 240
    i __targetLeft; // offset 256
    i __targetRight; // offset 260
    id __autoPose; // offset 264
    "TCButton" __autoButton; // offset 272
    id __rotatePrompt; // offset 280
    id __autoSpin; // offset 281
    "TCButton" __spinButton; // offset 288
    @"UIButton" __editButton; // offset 296
    @"UIButton" __cheatsButton; // offset 304
    @"UIButton" __doneButton; // offset 312
    @"UIButton" __resetButton; // offset 320
    "TCKeypad" __keypad; // offset 328
    @"UIButton" __padTrainerButton; // offset 336
    "TCChatPeek" __chatPeek; // offset 344
    @"UIView" __chatPeekButton; // offset 352
    id __pauseChatLastY; // offset 360
    @"UIButton" __chatButton; // offset 368
    "TCButton" __talkCircle; // offset 376
    "TCButton" __hudChatCircle; // offset 384
    id __inSession; // offset 392
    id __micOn; // offset 393
    i __talkMode; // offset 396
    i __stance; // offset 400
    i __menyooState; // offset 404
    @"UIButton" __contextButton; // offset 408
    @"UIButton" __customButton; // offset 416
    @"UIButton" __steerButton; // offset 424
    @"UIButton" __gyroButton; // offset 432
    @"UIButton" __layoutButton; // offset 440
    @"UIButton" __opacityButton; // offset 448
    @"UIButton" __keysButton; // offset 456
    id __gyroOn; // offset 464
    id __gyroFresh; // offset 465
    id __gyroX; // offset 472
    id __gyroY; // offset 480
    id __editHint; // offset 488
    i __editIndex; // offset 496
    @? __launcherDone; // offset 504
    @"UIView" __launcherView; // offset 512
    @"UIImageView" __backdrop; // offset 520
    id __mockMinimap; // offset 528
    id __mockPhone; // offset 536
    id __mockMenu; // offset 544
    i __softKeyIcon; // offset 552
    @"NSString" __softKeyText; // offset 560
    @"UIView" __shareSource; // offset 568

- (void)initWithFrame:; // @48@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16
- (void)circle:alpha:border:; // @40@0:8d16d24d32
- (void)textButton:action:; // @32@0:8@16:24
- (void)area; // {CGRect={CGPoint=dd}{CGSize=dd}}16@0:8
- (void)portrait; // B16@0:8
- (void)gameRect; // {CGRect={CGPoint=dd}{CGSize=dd}}16@0:8
- (void)pointFor:; // {CGPoint=dd}32@0:8{CGPoint=dd}16
- (void)anchorFor:; // {CGPoint=dd}24@0:8r^{TCDef=***SCfffICffcII}16
- (void)narrow; // B16@0:8
- (void)minimapRect; // {CGRect={CGPoint=dd}{CGSize=dd}}16@0:8
- (void)phoneRect; // {CGRect={CGPoint=dd}{CGSize=dd}}16@0:8
- (void)stickZone; // {CGRect={CGPoint=dd}{CGSize=dd}}16@0:8
- (void)buttonForDef:context:scale:; // @32@0:8r^{TCDef=***SCfffICffcII}16i24f28
- (void)defHidden:aiming:; // B28@0:8r^{TCDef=***SCfffICffcII}16B24
- (void)stickOn; // B16@0:8
- (void)stickHintShown; // B16@0:8
- (void)stickHintCenter; // {CGPoint=dd}16@0:8
- (void)rightStickMode; // B16@0:8
- (void)holdMode; // B16@0:8
- (void)rotateMode; // B16@0:8
- (void)autoSpinOn; // B16@0:8
- (void)rightSideX; // d16@0:8
- (void)rightStickHintCenter; // {CGPoint=dd}16@0:8
- (void)moveRightStickTo:base:; // v48@0:8{CGPoint=dd}16{CGPoint=dd}32
- (void)updateStickMode; // v16@0:8
- (void)autoPoseOn; // B16@0:8
- (void)updateAutoPose; // v16@0:8
- (void)setStickTargetsLeft:right:; // v24@0:8i16i20
- (void)hidePoseKnobs; // v16@0:8
- (void)toggleAutoPose; // v16@0:8
- (void)updateAutoSpin; // v16@0:8
- (void)toggleAutoSpin; // v16@0:8
- (void)mockLabel:; // @24@0:8@16
- (void)updateLauncherBackdrop; // v16@0:8
- (void)editFromLauncher:backdrop:done:; // v40@0:8@16@24@?32
- (void)applyWeaponFace:; // v24@0:8@16
- (void)promptLingers:; // B24@0:8r^{TCDef=***SCfffICffcII}16
- (void)promptLingerCheck; // v16@0:8
- (void)refresh; // v16@0:8
- (void)updatePrompts; // v16@0:8
- (void)releaseHiddenButtons; // v16@0:8
- (void)layoutSubviews; // v16@0:8
- (void)setContext:; // v20@0:8i16
- (void)setFeatures:; // v20@0:8I16
- (void)setSoftKeyIcon:text:; // v28@0:8i16@20
- (void)setPromptText:; // v24@0:8@16
- (void)setControllerPresent:; // v20@0:8B16
- (void)cardsStep:; // v24@0:8@16
- (void)publish; // v16@0:8
- (void)pagePixelsPerPoint; // d16@0:8
- (void)pointerAt:type:nudge:; // {CGPoint=dd}40@0:8{CGPoint=dd}16i32B36
- (void)onPage:; // B32@0:8{CGPoint=dd}16
- (void)clickAt:; // v32@0:8{CGPoint=dd}16
- (void)dragPage:; // v24@0:8d16
- (void)flingPage:; // v24@0:8d16
- (void)stopPage; // v16@0:8
- (void)leavePage; // v16@0:8
- (void)aimFlick:dx:dt:now:; // v48@0:8@16d24d32d40
- (void)setLookX:y:point:; // v28@0:8f16f20B24
- (void)buttonAt:; // @32@0:8{CGPoint=dd}16
- (void)hideMarkAt:; // @32@0:8{CGPoint=dd}16
- (void)hitTest:withEvent:; // @40@0:8{CGPoint=dd}16@32
- (void)touchesBegan:withEvent:; // v32@0:8@16@24
- (void)lookHoldCheck; // v16@0:8
- (void)touchWithRole:; // @20@0:8i16
- (void)shootAims:; // B24@0:8@16
- (void)hasRole:; // B20@0:8i16
- (void)touchesMoved:withEvent:; // v32@0:8@16@24
- (void)endTouches:cancelled:; // v28@0:8@16B24
- (void)touchesEnded:withEvent:; // v32@0:8@16@24
- (void)touchesCancelled:withEvent:; // v32@0:8@16@24
- (void)toggleKeypad; // v16@0:8
- (void)cancelAll; // v16@0:8
- (void)beginEditing; // v16@0:8
- (void)endEditing; // v16@0:8
- (void)pickContext:; // v20@0:8i16
- (void)toggleSteering; // v16@0:8
- (void)toggleGyro; // v16@0:8
- (void)updateGyro; // v16@0:8
- (void)gyroGravityX:y:; // v32@0:8d16d24
- (void)opacityMenus; // @16@0:8
- (void)saveOpacity:forKey:; // v32@0:8@16@24
- (void)pickCustom:; // v20@0:8i16
- (void)keysMenu; // @16@0:8
- (void)pickKey:slot:; // v28@0:8@16i24
- (void)resetLayout; // v16@0:8
- (void)showCheats; // v16@0:8
- (void)showInventoryWheel; // v16@0:8
- (void)fillWheel:section:page:; // v32@0:8@16i24i28
- (void)stanceCheck; // v16@0:8
- (void)sessionButtonsCheck; // v16@0:8
- (void)updateTalkCircle; // v16@0:8
- (void)talkUp; // v16@0:8
- (void)chatPeekFrame; // {CGRect={CGPoint=dd}{CGSize=dd}}16@0:8
- (void)dismissChatPeek; // v16@0:8
- (void)showChatPeekFrom:; // v24@0:8@16
- (void)holdPauseChat:; // v24@0:8@16
- (void)showRecentChat; // v16@0:8
- (void)topController; // @16@0:8
- (void)tell:message:; // v32@0:8@16@24
- (void)shareLayoutAsText:; // v20@0:8B16
- (void)importLayoutData:; // v24@0:8@16
- (void)importLayoutFromClipboard; // v16@0:8
- (void)importLayoutFromFiles; // v16@0:8
- (void)documentPicker:didPickDocumentsAtURLs:; // v32@0:8@16@24
- (void)shareSource; // @16@0:8
- (void)setShareSource:; // v24@0:8@16
- (void).cxx_destruct; // v16@0:8
- (void).cxx_construct; // @16@0:8
@end

@interface MacwinView
    id __mouseTouch; // offset 8
    id __pinchTouch; // offset 16
    id __ignoreRest; // offset 24
    id __pinchDistance; // offset 32

- (void)initWithFrame:; // @48@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16
- (void)pointerInteraction:styleForRegion:; // @32@0:8@16@24
- (void)touchAt:type:event:; // v36@0:8@16i24@28
- (void)pinchSpan; // d16@0:8
- (void)touchesBegan:withEvent:; // v32@0:8@16@24
- (void)touchesMoved:withEvent:; // v32@0:8@16@24
- (void)touchesEnded:withEvent:; // v32@0:8@16@24
- (void)touchesCancelled:withEvent:; // v32@0:8@16@24
- (void)hover:; // v24@0:8@16
- (void).cxx_destruct; // v16@0:8
@end

@interface MacwinViewController
- (void)loadView; // v16@0:8
- (void)prefersStatusBarHidden; // B16@0:8
- (void)prefersHomeIndicatorAutoHidden; // B16@0:8
- (void)preferredScreenEdgesDeferringSystemGestures; // Q16@0:8
- (void)prefersPointerLocked; // B16@0:8
- (void)canBecomeFirstResponder; // B16@0:8
- (void)pressesBegan:withEvent:; // v32@0:8@16@24
- (void)supportedInterfaceOrientations; // Q16@0:8
- (void)viewDidLayoutSubviews; // v16@0:8
@end

@interface MacwinTicker
- (void)tick:; // v24@0:8@16
@end

@interface MacwinSceneDelegate
    id __window; // offset 8

- (void)scene:willConnectToSession:options:; // v40@0:8@16@24@32
- (void)sceneDidBecomeActive:; // v24@0:8@16
- (void)sceneWillResignActive:; // v24@0:8@16
- (void)sceneDidEnterBackground:; // v24@0:8@16
- (void)sceneWillEnterForeground:; // v24@0:8@16
- (void)window; // @16@0:8
- (void)setWindow:; // v24@0:8@16
- (void).cxx_destruct; // v16@0:8
@end

@interface MacwinAppDelegate
- (void)application:didFinishLaunchingWithOptions:; // B32@0:8@16@24
- (void)applicationDidReceiveMemoryWarning:; // v24@0:8@16
- (void)applicationWillTerminate:; // v24@0:8@16
- (void)application:configurationForConnectingSceneSession:options:; // @40@0:8@16@24@32
@end

