namespace tremolo {
    PluginEditor::PluginEditor(PluginProcessor &p) : AudioProcessorEditor(&p) {
        background.setImage(juce::ImageCache::getFromMemory(
            assets::Background_png, assets::Background_pngSize));

        logo.setImage(
            juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));

        rateSlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);
        rateSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        rateSlider.setPopupDisplayEnabled(true, true, this);
        rateSlider.setRange(1, 30, 0.5);
        rateSlider.onValueChange = [this]() {
            DBG("Rate slider value: " << rateSlider.getValue());
        };
        rateSlider.setTextValueSuffix(" Hz");

        lfoCurveWidthSlider.setRange(0, 10, 1);
        lfoCurveWidthSlider.onValueChange = [this]() {
            lfoVisualizer.setStrokeWidth(lfoCurveWidthSlider.getValue());
            this->repaint();
        };

        addAndMakeVisible(background);
        addAndMakeVisible(logo);
        addAndMakeVisible(rateSlider);
        addAndMakeVisible(lfoCurveWidthSlider);
        addAndMakeVisible(lfoVisualizer);

        // Make sure that before the constructor has finished, you've set the
        // editor's size to whatever you need it to be.
        setSize(540, 270+30);
    }

    void PluginEditor::resized() {
        auto bounds = getLocalBounds();
        bounds.removeFromBottom(30);

        background.setBounds(bounds);

        logo.setBounds({16, 16, 105, 24});

        auto rateSliderBounds = bounds;
        rateSliderBounds.removeFromLeft(230);
        rateSliderBounds.removeFromRight(230);
        rateSliderBounds.removeFromTop(40);
        rateSliderBounds.removeFromBottom(150);
        rateSlider.setBounds(rateSliderBounds);

        auto curveWidthBounds = getLocalBounds();
        curveWidthBounds.removeFromRight(getWidth()/2);
        curveWidthBounds.removeFromTop(getHeight()-30);
        lfoCurveWidthSlider.setBounds(curveWidthBounds);

        lfoVisualizer.setBounds({18, 149, 504, 92});
    }
} // namespace tremolo
