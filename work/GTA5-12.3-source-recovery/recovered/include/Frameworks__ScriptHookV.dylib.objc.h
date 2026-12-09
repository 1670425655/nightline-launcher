// ObjC 类元数据转储（从 Frameworks__ScriptHookV.dylib 解析）
// 共 13 个类

@interface PHPadTable
    @"NSIndexPath" __padPath; // offset 8

- (void)padStyle:on:; // v28@0:8@16B24
- (void)tableView:willDisplayCell:forRowAtIndexPath:; // v40@0:8@16@24@32
- (void)padValid:; // B24@0:8@16
- (void)padMove:; // v24@0:8@16
- (void)padFirstFrom:dir:; // @32@0:8q16q24
- (void)padStep:; // v24@0:8q16
- (void)padAdjust:dir:; // v28@0:8@16i24
- (void)padPressed:; // v24@0:8q16
- (void)viewDidAppear:; // v20@0:8B16
- (void)padPath; // @16@0:8
- (void)setPadPath:; // v24@0:8@16
- (void).cxx_destruct; // v16@0:8
@end

@interface FXRow
    f __lo; // offset 8
    f __hi; // offset 12
    @"NSString" __title; // offset 16
    @"NSString" __key; // offset 24
    q __kind; // offset 32

- (void)title; // @16@0:8
- (void)setTitle:; // v24@0:8@16
- (void)key; // @16@0:8
- (void)setKey:; // v24@0:8@16
- (void)kind; // q16@0:8
- (void)setKind:; // v24@0:8q16
- (void)lo; // f16@0:8
- (void)setLo:; // v20@0:8f16
- (void)hi; // f16@0:8
- (void)setHi:; // v20@0:8f16
- (void).cxx_destruct; // v16@0:8
@end

@interface FXSettingsController : PHPadTable
    id __sections; // offset 16
    id __headers; // offset 24
    id __footers; // offset 32

- (void)init; // @16@0:8
- (void)viewWillAppear:; // v20@0:8B16
- (void)numberOfSectionsInTableView:; // q24@0:8@16
- (void)tableView:numberOfRowsInSection:; // q32@0:8@16q24
- (void)tableView:titleForHeaderInSection:; // @32@0:8@16q24
- (void)tableView:titleForFooterInSection:; // @32@0:8@16q24
- (void)tableView:cellForRowAtIndexPath:; // @32@0:8@16@24
- (void)say:msg:; // v32@0:8@16@24
- (void)tableView:didSelectRowAtIndexPath:; // v32@0:8@16@24
- (void)documentPicker:didPickDocumentsAtURLs:; // v32@0:8@16@24
- (void)rowForTag:; // @24@0:8q16
- (void)switched:; // v24@0:8@16
- (void)slid:; // v24@0:8@16
- (void)preset:; // v24@0:8@16
- (void)refreshStatus; // v16@0:8
- (void)sections; // @16@0:8
- (void)setSections:; // v24@0:8@16
- (void)headers; // @16@0:8
- (void)setHeaders:; // v24@0:8@16
- (void)footers; // @16@0:8
- (void)setFooters:; // v24@0:8@16
- (void).cxx_destruct; // v16@0:8
@end

@interface PHPickerController : PHPadTable
    id __items; // offset 16
    id __onPick; // offset 24
    @"NSMutableArray" __secs; // offset 32
    @"NSMutableArray" __heads; // offset 40
    @"NSString" __foot; // offset 48

- (void)viewDidLoad; // v16@0:8
- (void)numberOfSectionsInTableView:; // q24@0:8@16
- (void)tableView:numberOfRowsInSection:; // q32@0:8@16q24
- (void)tableView:titleForHeaderInSection:; // @32@0:8@16q24
- (void)tableView:titleForFooterInSection:; // @32@0:8@16q24
- (void)tableView:cellForRowAtIndexPath:; // @32@0:8@16@24
- (void)tableView:didSelectRowAtIndexPath:; // v32@0:8@16@24
- (void)items; // @16@0:8
- (void)setItems:; // v24@0:8@16
- (void)onPick; // @?16@0:8
- (void)setOnPick:; // v24@0:8@?16
- (void)secs; // @16@0:8
- (void)setSecs:; // v24@0:8@16
- (void)heads; // @16@0:8
- (void)setHeads:; // v24@0:8@16
- (void)foot; // @16@0:8
- (void)setFoot:; // v24@0:8@16
- (void).cxx_destruct; // v16@0:8
@end

@interface SHMenuController : PHPadTable
    id __rows; // offset 16
    id __heads; // offset 24
    id __foots; // offset 32
    " __timer; // offset 40

- (void)init; // @16@0:8
- (void)build; // v16@0:8
- (void)viewWillAppear:; // v20@0:8B16
- (void)viewWillDisappear:; // v20@0:8B16
- (void)numberOfSectionsInTableView:; // q24@0:8@16
- (void)tableView:numberOfRowsInSection:; // q32@0:8@16q24
- (void)tableView:titleForHeaderInSection:; // @32@0:8@16q24
- (void)tableView:titleForFooterInSection:; // @32@0:8@16q24
- (void)tableView:cellForRowAtIndexPath:; // @32@0:8@16@24
- (void)toggled:; // v24@0:8@16
- (void)timePicked:; // v24@0:8@16
- (void)say:msg:; // v32@0:8@16@24
- (void)tableView:didSelectRowAtIndexPath:; // v32@0:8@16@24
- (void).cxx_destruct; // v16@0:8
@end

@interface PHTextEditor
    id __tv; // offset 8
    id __enc; // offset 16
    @"NSString" __path; // offset 24

- (void)viewDidLoad; // v16@0:8
- (void)save; // v16@0:8
- (void)path; // @16@0:8
- (void)setPath:; // v24@0:8@16
- (void).cxx_destruct; // v16@0:8
@end

@interface PHModsController : PHPadTable
    @"NSMutableArray" __menus; // offset 16
    @"NSMutableArray" __files; // offset 24
    @"NSMutableArray" __crashed; // offset 32
    @"NSMutableArray" __configs; // offset 40

- (void)init; // @16@0:8
- (void)load; // v16@0:8
- (void)viewWillAppear:; // v20@0:8B16
- (void)numberOfSectionsInTableView:; // q24@0:8@16
- (void)tableView:numberOfRowsInSection:; // q32@0:8@16q24
- (void)tableView:titleForHeaderInSection:; // @32@0:8@16q24
- (void)tableView:titleForFooterInSection:; // @32@0:8@16q24
- (void)tableView:cellForRowAtIndexPath:; // @32@0:8@16@24
- (void)say:msg:; // v32@0:8@16@24
- (void)fileSwitched:; // v24@0:8@16
- (void)crashSwitched:; // v24@0:8@16
- (void)tableView:didSelectRowAtIndexPath:; // v32@0:8@16@24
- (void).cxx_destruct; // v16@0:8
@end

@interface PHAddonsController : PHPadTable
- (void)init; // @16@0:8
- (void)viewDidLoad; // v16@0:8
- (void)done; // v16@0:8
- (void)tableView:numberOfRowsInSection:; // q32@0:8@16q24
- (void)tableView:titleForFooterInSection:; // @32@0:8@16q24
- (void)tableView:cellForRowAtIndexPath:; // @32@0:8@16@24
- (void)tableView:didSelectRowAtIndexPath:; // v32@0:8@16@24
@end

@interface PHTouchWindow
- (void)hitTest:withEvent:; // @40@0:8{CGPoint=dd}16@32
@end

@interface PHTouchView
    {CGPoint="x"d"y"d} __start; // offset 8
    {CGPoint="x"d"y"d} __last; // offset 24
    id __t0; // offset 40
    id __acc; // offset 48
    id __scrolled; // offset 56
    id __multi; // offset 57

- (void)initWithFrame:; // @48@0:8{CGRect={CGPoint=dd}{CGSize=dd}}16
- (void)touchesBegan:withEvent:; // v32@0:8@16@24
- (void)touchesMoved:withEvent:; // v32@0:8@16@24
- (void)touchesEnded:withEvent:; // v32@0:8@16@24
- (void)touchesCancelled:withEvent:; // v32@0:8@16@24
@end

@interface PHPadVC
- (void)loadView; // v16@0:8
- (void)padDown:; // v24@0:8@16
- (void)padUp:; // v24@0:8@16
- (void)nitroDown; // v16@0:8
- (void)nitroUp; // v16@0:8
- (void)viewDidLayoutSubviews; // v16@0:8
- (void)supportedInterfaceOrientations; // Q16@0:8
- (void)shouldAutorotate; // B16@0:8
- (void)prefersStatusBarHidden; // B16@0:8
- (void)prefersHomeIndicatorAutoHidden; // B16@0:8
- (void)preferredScreenEdgesDeferringSystemGestures; // Q16@0:8
@end

@interface PHShrinkFlow
    id __host; // offset 8

- (void)start; // v16@0:8
- (void)alert:msg:; // v32@0:8@16@24
- (void)documentPicker:didPickDocumentsAtURLs:; // v32@0:8@16@24
- (void)run:repair:interiors:; // v32@0:8@16B24B28
- (void)finished:msg:path:; // v36@0:8i16@20@28
- (void)host; // @16@0:8
- (void)setHost:; // v24@0:8@16
- (void).cxx_destruct; // v16@0:8
@end

@interface description
    id _null; // offset 1735289344
    id _null; // offset 1952542720
    id _null; // offset 6845440
    id _null; // offset 1819243008
    id _null; // offset 1426094080
    id _null; // offset 1668441088
    id _null; // offset 6579200
    id _null; // offset 7566336
    id _null; // offset 1920103424
    id _null; // offset 1593850468
    id _null; // offset 1701733376
    id _null; // offset 1866688512
    id _null; // offset 1593850880
    id _null; // offset 1409312768
    id _null; // offset 1397629952
    id _null; // offset 1310867456
    id _null; // offset 1079246848
    id _null; // offset 1852731392
    id _null; // offset 1953068032
    id _null; // offset 740452352
    id _null; // offset 1397629952
    id _null; // offset 1852792832
    id _null; // offset 1231974400
    id _null; // offset 1768321024
    id _null; // offset 1869562880
    id _null; // offset 979923968
    id _null; // offset 1751475200
    id _null; // offset 1701666560
    id _null; // offset 1734439936
    id _null; // offset 1593865216
    id _null; // offset 1701402624
    id _null; // offset 980575232
    id _null; // offset 1952670720
    id _null; // offset 1701278720
    id _null; // offset 1700029440
    id _null; // offset 980575232
    id _null; // offset 1416131584
    id _null; // offset 1819041792
    id _null; // offset 3830784
    id _null; // offset 1667591168
    id _null; // offset 1918959616
    id _null; // offset 1936028672
    id _null; // offset 6648832
    id _null; // offset 1936607232
    id _null; // offset 1684948992
    id _null; // offset 1702126592
    id _null; // offset 1819239424
    id _null; // offset 1869377536
    id _null; // offset 1852403712
    id _null; // offset 1113875456
    id _null; // offset 1634755584
    id _null; // offset 1752459264
    id _null; // offset 1953461248
    id _null; // offset 979923968
    id _null; // offset 1986949120
    id _null; // offset 1953395712
    id _null; // offset 1784836096
    id _null; // offset 1952539648
    id _null; // offset 1952540672
    id _null; // offset 1660959744
    id _null; // offset 1280463872
    id _null; // offset 1701273600
    id _null; // offset 2019910656
    id _null; // offset 1869771776
    id _null; // offset 1852140544
    id _null; // offset 1868824576
    id _null; // offset 1433682432
    id _null; // offset 979657728
    id _null; // offset 1701671936
    id _null; // offset 1701603328
    id _null; // offset 1885688832
    id _null; // offset 1852401664
    id _null; // offset 1634692096
    id _null; // offset 1818318848
    id _null; // offset 1400070144
    id _null; // offset 1953069056
    id _null; // offset 1752457216
    id _null; // offset 1850304512
    id _null; // offset 1416916992
    id _null; // offset 1702119424
    id _null; // offset 1767339008
    id _null; // offset 1952670208
    id _null; // offset 1919906816
    id _null; // offset 1953060864
    id _null; // offset 1399354368
    id _null; // offset 1718187008
    id _null; // offset 980706304
    id _null; // offset 1953392640
    id _null; // offset 6648832
    id _null; // offset 1684301824
    id _null; // offset 1936261120
    id _null; // offset 1953038440
    id _null; // offset 1886220288
    id _null; // offset 1684107264
    id _null; // offset 1811968000
    id _null; // offset 1970104320
    id _null; // offset 2053723136
    id _null; // offset 979923968
    id _null; // offset 1852785664
    id _null; // offset 1749246976

- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)����; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)�_�; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // �
- (void)null; // 
- (void)null; // �
- (void)null; // 
- (void)(�[�!}�hh�a; // 
- (void)null; // "���M���
- (void)null; // BD��S
- (void)null; // 
- (void)null; // 
- (void)null; // ]A�
- (void)O��{���; // @�nA�o��
- (void)U?$char_traits@D@std@@@std@@MEAAHH@Z; // �	
- (void)TEXT_TO_ENTITY; // F
- (void)s���@��; // �1���@�
- (void)h�
88@9h�
8<@9h�
8�{A��O¨�_��O���{��C; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void)null; // 
- (void); // 
- (void)null; // P<
- (void)null; // 
- (void)�� ; // �#
- (void)null; // 
- (void)null; // 
@end

