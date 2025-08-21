# Simulation-Three-Light-Traffic-Light

This is a simulation of a three light traffic light built using an ESP32 using the Arduino platform. it switches states between green, yellow, red and red-yellow and gives both audio and visual feedback on the state of the light.

For input, the traffic light takes a button press letting the light know to turn from green to red to allow pedestrians to cross. One the button is activated, the light stays green for five more seconds before turning to yellow state then red. It will stay in the red state for ten seconds before switching to the red-yellow state then green state.

For visual output, there is a trio of LEDs in the colors of green, yellow, and red respectively. Furthermore, a buzzer is also used for audio input, and switches between on and off at different intervals depending on the state of the traffic light.

