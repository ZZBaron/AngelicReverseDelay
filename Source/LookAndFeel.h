#pragma once
#include <JuceHeader.h>

class AngelicLookAndFeel : public juce::LookAndFeel_V4 {
public:
  AngelicLookAndFeel() {
    // Set color scheme
    setColour(juce::Slider::thumbColourId, juce::Colour(0xff9d7cbf));
    setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff6a4c93));
    setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff3d2c52));
    setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff6a4c93));

    setColour(juce::Label::textColourId, juce::Colours::white);

    setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff2a2040));
    setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff6a4c93));
    setColour(juce::ComboBox::textColourId, juce::Colours::white);
    setColour(juce::ComboBox::arrowColourId, juce::Colour(0xff9d7cbf));

    setColour(juce::ToggleButton::textColourId, juce::Colours::white);
    setColour(juce::ToggleButton::tickColourId, juce::Colour(0xff6a4c93));
    setColour(juce::ToggleButton::tickDisabledColourId, juce::Colour(0xff3d2c52));

    setColour(juce::PopupMenu::backgroundColourId, juce::Colour(0xff2a2040));
    setColour(juce::PopupMenu::textColourId, juce::Colours::white);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, juce::Colour(0xff6a4c93));
  }

  // ============================================================================
  // ROTARY SLIDER (KNOBS)
  // ============================================================================
  void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height, float sliderPosProportional,
                        float rotaryStartAngle, float rotaryEndAngle, juce::Slider& slider) override {
    auto bounds = juce::Rectangle<int>(x, y, width, height).toFloat().reduced(10);
    auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f;
    auto toAngle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);
    auto lineW = juce::jmin(8.0f, radius * 0.5f);
    auto arcRadius = radius - lineW * 0.5f;

    // Draw outer ring/track
    juce::Path backgroundArc;
    backgroundArc.addCentredArc(bounds.getCentreX(), bounds.getCentreY(), arcRadius, arcRadius, 0.0f, rotaryStartAngle,
                                rotaryEndAngle, true);

    g.setColour(findColour(juce::Slider::rotarySliderOutlineColourId));
    g.strokePath(backgroundArc,
                 juce::PathStrokeType(lineW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Draw filled arc up to current value
    if (slider.isEnabled()) {
      juce::Path valueArc;
      valueArc.addCentredArc(bounds.getCentreX(), bounds.getCentreY(), arcRadius, arcRadius, 0.0f, rotaryStartAngle,
                             toAngle, true);

      // Create gradient for the value arc
      juce::ColourGradient gradient(findColour(juce::Slider::rotarySliderFillColourId), bounds.getX(), bounds.getY(),
                                    findColour(juce::Slider::rotarySliderFillColourId).brighter(0.3f),
                                    bounds.getRight(), bounds.getBottom(), false);
      g.setGradientFill(gradient);
      g.strokePath(valueArc, juce::PathStrokeType(lineW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // Draw center circle/knob body
    auto knobRadius = radius * 0.6f;
    juce::Rectangle<float> knobBounds(bounds.getCentreX() - knobRadius, bounds.getCentreY() - knobRadius,
                                      knobRadius * 2.0f, knobRadius * 2.0f);

    // Add subtle 3D effect to knob
    juce::ColourGradient knobGradient(findColour(juce::Slider::rotarySliderFillColourId).brighter(0.4f),
                                      knobBounds.getCentreX(), knobBounds.getY(),
                                      findColour(juce::Slider::rotarySliderFillColourId).darker(0.3f),
                                      knobBounds.getCentreX(), knobBounds.getBottom(), false);
    g.setGradientFill(knobGradient);
    g.fillEllipse(knobBounds);

    // Draw knob outline
    g.setColour(findColour(juce::Slider::rotarySliderOutlineColourId));
    g.drawEllipse(knobBounds, 2.0f);

    // Draw pointer/indicator
    juce::Path pointer;
    auto pointerLength = radius * 0.4f;
    auto pointerThickness = lineW * 0.5f;
    pointer.addRectangle(-pointerThickness * 0.5f, -radius, pointerThickness, pointerLength);
    pointer.applyTransform(
        juce::AffineTransform::rotation(toAngle).translated(bounds.getCentreX(), bounds.getCentreY()));

    g.setColour(juce::Colours::white);
    g.fillPath(pointer);

    // Add a center dot for polish
    g.fillEllipse(bounds.getCentreX() - 3, bounds.getCentreY() - 3, 6, 6);
  }

  // ============================================================================
  // SLIDER TEXTBOX
  // ============================================================================
  juce::Label* createSliderTextBox(juce::Slider& slider) override {
    auto* l = LookAndFeel_V4::createSliderTextBox(slider);

    l->setFont(juce::Font("Arial", 14.0f, juce::Font::plain));
    l->setJustificationType(juce::Justification::centred);
    l->setColour(juce::Label::textColourId, juce::Colours::white);
    l->setColour(juce::Label::backgroundColourId, juce::Colour(0xff2a2040));
    l->setColour(juce::Label::outlineColourId, findColour(juce::Slider::textBoxOutlineColourId));

    return l;
  }

  // ============================================================================
  // TOGGLE BUTTON
  // ============================================================================
  void drawToggleButton(juce::Graphics& g, juce::ToggleButton& button, bool shouldDrawButtonAsHighlighted,
                        bool shouldDrawButtonAsDown) override {
    auto bounds = button.getLocalBounds().toFloat().reduced(2);
    auto cornerSize = 4.0f;

    // Background
    if (button.getToggleState()) {
      // Active state - gradient
      juce::ColourGradient gradient(findColour(juce::Slider::rotarySliderFillColourId), bounds.getX(), bounds.getY(),
                                    findColour(juce::Slider::rotarySliderFillColourId).darker(0.3f), bounds.getX(),
                                    bounds.getBottom(), false);
      g.setGradientFill(gradient);
    }
    else {
      // Inactive state
      g.setColour(juce::Colour(0xff2a2040));
    }

    g.fillRoundedRectangle(bounds, cornerSize);

    // Border
    g.setColour(shouldDrawButtonAsHighlighted ? findColour(juce::Slider::rotarySliderFillColourId).brighter()
                                              : findColour(juce::Slider::rotarySliderOutlineColourId));
    g.drawRoundedRectangle(bounds, cornerSize, 2.0f);

    // Text
    g.setColour(button.findColour(juce::ToggleButton::textColourId));
    g.setFont(juce::Font("Arial", 16.0f, juce::Font::bold));
    g.drawText(button.getButtonText(), bounds, juce::Justification::centred);
  }

  // ============================================================================
  // COMBOBOX
  // ============================================================================
  void drawComboBox(juce::Graphics& g, int width, int height, bool isButtonDown, int buttonX, int buttonY, int buttonW,
                    int buttonH, juce::ComboBox& box) override {
    auto cornerSize = 4.0f;
    juce::Rectangle<int> boxBounds(0, 0, width, height);

    // Background
    g.setColour(box.findColour(juce::ComboBox::backgroundColourId));
    g.fillRoundedRectangle(boxBounds.toFloat(), cornerSize);

    // Border
    g.setColour(box.findColour(juce::ComboBox::outlineColourId));
    g.drawRoundedRectangle(boxBounds.toFloat().reduced(0.5f, 0.5f), cornerSize, 1.0f);

    // Arrow button area
    juce::Rectangle<int> arrowZone(width - 20, 0, 20, height);

    // Draw arrow
    juce::Path path;
    path.startNewSubPath(arrowZone.getX() + 5.0f, arrowZone.getCentreY() - 2.0f);
    path.lineTo(arrowZone.getCentreX(), arrowZone.getCentreY() + 3.0f);
    path.lineTo(arrowZone.getRight() - 5.0f, arrowZone.getCentreY() - 2.0f);

    g.setColour(box.findColour(juce::ComboBox::arrowColourId).withAlpha(box.isEnabled() ? 0.9f : 0.3f));
    g.strokePath(path, juce::PathStrokeType(2.0f));
  }

  void positionComboBoxText(juce::ComboBox& box, juce::Label& label) override {
    label.setBounds(1, 1, box.getWidth() - 25, box.getHeight() - 2);
    label.setFont(juce::Font("Arial", 14.0f, juce::Font::plain));
    label.setJustificationType(juce::Justification::centredLeft);
  }

  // ============================================================================
  // POPUP MENU (Dropdown menu styling)
  // ============================================================================
  void drawPopupMenuBackground(juce::Graphics& g, int width, int height) override {
    g.fillAll(findColour(juce::PopupMenu::backgroundColourId));
    g.setColour(findColour(juce::ComboBox::outlineColourId));
    g.drawRect(0, 0, width, height, 1);
  }

  void drawPopupMenuItem(juce::Graphics& g, const juce::Rectangle<int>& area, bool isSeparator, bool isActive,
                         bool isHighlighted, bool isTicked, bool hasSubMenu, const juce::String& text,
                         const juce::String& shortcutKeyText, const juce::Drawable* icon,
                         const juce::Colour* textColour) override {
    if (isSeparator) {
      auto r = area.reduced(5, 0);
      r.removeFromTop(r.getHeight() / 2 - 1);
      g.setColour(findColour(juce::ComboBox::outlineColourId));
      g.fillRect(r.removeFromTop(1));
      return;
    }

    auto textColourToUse = findColour(juce::PopupMenu::textColourId);

    if (isHighlighted && isActive) {
      g.setColour(findColour(juce::PopupMenu::highlightedBackgroundColourId));
      g.fillRect(area);
      textColourToUse = juce::Colours::white;
    }

    if (!isActive)
      textColourToUse = textColourToUse.withMultipliedAlpha(0.3f);

    auto r = area.reduced(1);

    g.setColour(textColourToUse);
    g.setFont(juce::Font("Arial", 14.0f, juce::Font::plain));

    auto textX = r.getX() + 10;
    r.removeFromLeft(textX);
    g.drawFittedText(text, r, juce::Justification::centredLeft, 1);
  }

private:

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AngelicLookAndFeel)
};