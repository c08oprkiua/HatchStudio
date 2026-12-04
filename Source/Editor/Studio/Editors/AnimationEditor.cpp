#include "AnimationEditor.hpp"
#include "UI/Controls/ScrollBar.hpp"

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

    Panel *left_panel = new Panel;
    Panel *center_panel = new Panel;
    Panel *right_panel = new Panel;

    SplitA = new SplitContainer;
    SplitB = new SplitContainer;


    //Controls.Add(Control *control);
}

AnimationEditor::~AnimationEditor() {

}
