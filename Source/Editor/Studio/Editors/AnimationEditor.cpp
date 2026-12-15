#include "AnimationEditor.hpp"
#include "UI/Controls/Button.hpp"
#include "UI/Controls/ComboBox.hpp"
#include "UI/Controls/NumericUpDownBox.hpp"
#include "UI/Controls/TabControls.hpp"

const int UI_color_clear = Color(0xFF, 0xFF, 0xFF, 0x00);
const int UI_bg_color = Color(0x21252B, 0xFF);

static const int FONT_HEIGHT = 20;
static const int PADDING = 8;

#define SET_PARENT(control)\
    StackParent = control; LastControl = control;

#define ADD_VERTICAL_ELEMENT(type, constructor, name)\
    type *name = new type constructor;\
    name->Location = { PADDING, LastControl->Location.Y + FONT_HEIGHT + PADDING };\
    name->Dock = DOCK_TOP;\
    name->BackColor = BackColor;\
    StackParent->Controls.Add(name);\
    LastControl = name;\

#define SET_VERTICAL_ELEMENT(type, constructor, name)\
    name = new type constructor;\
    name->Location = { PADDING, LastControl->Location.Y + FONT_HEIGHT + PADDING };\
    name->Dock = DOCK_TOP;\
    name->BackColor = BackColor;\
    StackParent->Controls.Add(name);\
    LastControl = name;\

#define ADD_HORIZONTAL_ELEMENT(type, constructor, name)\
    type *name = new type constructor;\
    name->Location = { LastControl->Location.X + LastControl->Size.Get().W + PADDING, LastControl->Location.Y };\
    name->Dock = DOCK_LEFT;\
    name->BackColor = BackColor;\
    StackParent->Controls.Add(name);\
    LastControl = name;\

#define ADD_CONTAINER(type, constructor, name)\
    type *name = new type constructor;\
    name->Dock = DOCK_FILL;\
    name->BackColor = BackColor;\
    StackParent = name;\
    LastControl = name;


void AnimationEditor::New(){

    SetTitle("NewAnimation.bin");

}

bool AnimationEditor::Open() {
    return false;
}

bool AnimationEditor::Save() { return false; }

int AnimationEditor::GetEditorType() { return EditorTypes::ANIMATION; }


AnimationEditor::AnimationEditor() {
    //Init UI
    Dock = DOCK_FILL;
    Padding = 0;

    Control *LastControl;
    Control *StackParent;

    BackColor = UI_bg_color;

    SplitL = new SplitContainer;
    SplitL->Dock = DOCK_FILL;
    SplitL->FixedPanel = SplitPanelFix::Panel1;
    SplitL->Panel1MinSize = 200;

    SplitR = new SplitContainer;
    SplitR->Dock = DOCK_FILL;
    SplitR->FixedPanel = SplitPanelFix::Panel2;
    SplitR->Panel2MinSize = 200;


    SplitL->Panel2->Controls.Add(SplitR);

    SplitterPanel *LeftPanel = SplitL->Panel1;
    SplitterPanel *CenterPanel = SplitR->Panel1;
    SplitterPanel *RightPanel = SplitR->Panel2;

    LeftPanel->ForeColor = UI_color_clear;
    LeftPanel->BackColor = BackColor;
    LeftPanel->MinimumSize = {1000, 0};
    LeftPanel->Dock = DOCK_FILL;

    CenterPanel->ForeColor = UI_color_clear;
    CenterPanel->BackColor = BackColor;
    CenterPanel->Dock = DOCK_FILL;

    RightPanel->ForeColor = UI_color_clear;
    RightPanel->BackColor = BackColor;
    RightPanel->MinimumSize = {1000, 0};


    //Left Panel
    ADD_CONTAINER(ScrollableControl, (), LeftPanel2);
    LeftPanel2->DoHScroll = false;

    ADD_VERTICAL_ELEMENT(Label, ("Sprite sheets:"), SheetsLabel);
    ADD_VERTICAL_ELEMENT(ComboBox, (), SheetOptions);
    SheetList = &SheetOptions->Items;
    SheetList->Add("Sheet placeholder 1");
    SheetList->Add("Sheet placeholder 2");
    ADD_VERTICAL_ELEMENT(Label, ("Hitboxes:"), HitboxesLabel);
    SET_VERTICAL_ELEMENT(ComboBox, (), HitboxesOptions);
    HitboxesOptions->Items.Add("Inner Hitbox");
    HitboxesOptions->Items.Add("Outer Hitbox");
    HitboxesOptions->Select(0);
    ADD_VERTICAL_ELEMENT(Label, ("Animations:"), AnimsLabel);
    ADD_VERTICAL_ELEMENT(ComboBox, (), AnimsList);
    AnimList = &AnimsList->Items;

    LeftPanel->Controls.Add(LeftPanel2);

    //Right panel
    // TODO: Maybe it would be useful to split this into its own class so that other editors could reuse it?

    SET_PARENT(RightPanel);
    ADD_VERTICAL_ELEMENT(Label, ("Current Animation: %s | Frame %i"), RightHeaderLabel);

    ADD_VERTICAL_ELEMENT(Button, ("Animation Settings"), AnimSettingsToggle);

    // TODO: If/when TableLayoutPanel is implemented, assuming that works how I think it will, change
    // the subpanels to 2 wide by however many entries, so there's always a label on the left and edit on the right

    ADD_VERTICAL_ELEMENT(FlowLayoutPanel, (), AnimSettingsFlow);
    AnimSettingsFlow->AutoSize = true;
    AnimSettingsFlow->AutoSizeMode = AUTOSIZEMODE_GROWONLY;
    AnimSettingsFlow->FlowDirection = FlowDirection::LEFT_TO_RIGHT;
    AnimSettingsFlow->WrapContents = false;
    SET_PARENT(AnimSettingsFlow);

    ADD_VERTICAL_ELEMENT(Label, ("Speed"), SpeedLabel);
    ADD_HORIZONTAL_ELEMENT(NumericUpDown, (), SpeedAdjuster);
    SpeedAdjuster->IsInteger = true;
    SpeedAdjuster->Value = 1.0;
    SpeedAdjuster->Minimum = 0.0;
    SpeedAdjuster->Maximum = 255;
    LastControl = SpeedLabel;
    ADD_VERTICAL_ELEMENT(Label, ("Loop Index"), LoopIdxLabel);
    ADD_HORIZONTAL_ELEMENT(NumericUpDown, (), LoopIdxAdjuster);
    LoopIdxAdjuster->IsInteger = true;
    LoopIdxAdjuster->Value = 0.0;
    LastControl = LoopIdxLabel;
    ADD_VERTICAL_ELEMENT(Label, ("Rotation Type"), RotTypeLabel);
    ADD_HORIZONTAL_ELEMENT(ComboBox, (), RotTypeMenu);
    RotTypeMenu->Items.Add("Default Rotation");
    RotTypeMenu->Items.Add("Full Engine Rotation");
    RotTypeMenu->Items.Add("45 Degree Rotation");
    RotTypeMenu->Items.Add("90-degree Rotation");
    RotTypeMenu->Items.Add("Static Rotation Using Extra Frames");
    //RotTypeMenu->Items.Add("Half-Engine Rotation");
    //RotTypeMenu->Items.Add("135/225 Degree Rotation"); //may be wrong?
    //RotTypeMenu->Items.Add("Just 135 Degree Rotation");
    RotTypeMenu->Select(0);

    //Center Panel

    ADD_CONTAINER(TabControl, (), CenterTabs);
    CenterTabs->Alignment = TabAlignment::Top;
    CenterTabs->MaxSize = 5000; //expand to 50/50 the two tabs

    ADD_CONTAINER(TabPage, ("Frame Selector"), SheetScreen);

    ADD_VERTICAL_ELEMENT(FlowLayoutPanel, (), SheetScreenFlow);
    SheetScreenFlow->FlowDirection = FlowDirection::LEFT_TO_RIGHT;
    SheetScreenFlow->WrapContents = false;

    SET_PARENT(SheetScreenFlow);

    ADD_HORIZONTAL_ELEMENT(CheckBox, ("Draw Frame Shadowbox"), DrawFrameBox);
    ADD_HORIZONTAL_ELEMENT(CheckBox, ("Draw Transparency"), DrawTransparencyButtonS);

    CenterTabs->TabPages.Insert(0, SheetScreen);

    ADD_CONTAINER(TabPage, ("Playback / Animating"), AnimScreen);

    ADD_VERTICAL_ELEMENT(FlowLayoutPanel, (), AnimScreenFlow);
    AnimScreenFlow->FlowDirection = FlowDirection::LEFT_TO_RIGHT;
    AnimScreenFlow->WrapContents = false;

    SET_PARENT(AnimScreenFlow);

    ADD_HORIZONTAL_ELEMENT(CheckBox, ("Draw Hitbox"), DrawHitboxButton);
    ADD_HORIZONTAL_ELEMENT(CheckBox, ("Draw Origin Crosshair"), DrawCrossButton);
    ADD_HORIZONTAL_ELEMENT(CheckBox, ("Draw Transparency"), DrawTransparencyButtonA);

    CenterTabs->TabPages.Insert(1, AnimScreen);

    CenterPanel->Controls.Add(CenterTabs);

    //Base UI

    //SplitV->Controls.Add(SplitL);
    //Controls.Add(SplitV);
    Controls.Add(SplitL);

}

AnimationEditor::~AnimationEditor() {

}
