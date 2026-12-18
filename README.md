# Puara

This addon provides a collection of powerful, real-time gesture and biodata processing nodes for your [ossia score](https://ossia.io) projects.

Easily analyze data from motion sensors (like accelerometers and gyroscopes), biometric sensors (like heart rate and GSR), and simple buttons directly within your score environment.

# Available Nodes

This addon adds the following processes in your library, under categories such as Gestures, Biodata, and Analysis:

- BioData Heart: Processes a raw heart signal to extract BPM, beat events, and other metrics.
- BioData Skin Conductance: Analyzes a skin conductance signal to get its tonic (SCL) and phasic (SCR) components.
- Breath: Follows a breath sensor (smoothed level, start, end and tongue attacks, blow or draw).
- Brush Rub: Measures the movement of one touch position, signed (brush) and unsigned (rub).
- Button Processor: Detects single taps, double taps, triple taps, and holds from a simple button input.
- Derivative: Velocity, acceleration and jerk of a signal.
- Envelope Follower (control): Follows the amplitude of a control signal, with an attack and a release.
- Freefall: Detects that a device falls or is thrown, and for how long.
- Gesture Recognizer: A comprehensive node for analyzing IMU and biodata to get jab, shake, tilt, roll, heart rate, and GSR values simultaneously.
- Heading: Compass heading corrected for the tilt of the device, from an accelerometer and a calibrated magnetometer.
- Impact: Detects hits and drum strokes in a signal that jumps and falls back.
- Jab (1D, 2D, 3D): Detects sharp, sudden "jab" motions using accelerometer data on one, two, or three axes. Each jab sends one value with its direction (sign) and its strength.
- Leaky Integrator: A simple utility node for smoothing signals over time.
- Multitouch: Pinch (scale), twist (rotation) and pan from two touch points.
- Peak Detection: A versatile node to detect peaks in any continuous data stream.
- Pointer: Where a handheld device points (azimuth and elevation), from a quaternion or the angles of a phone browser, with calibration gestures.
- Pointer Plane: Where the direction of a Pointer meets a flat screen.
- Pointer Sphere: Where the direction of a Pointer meets a dome, with the position on a fisheye (domemaster) and on an equirectangular image.
- Power Band: Calculates the amount of energy within a specific frequency band from a Power Spectral Density (PSD) input.
- Rhythm Tracker: Tempo and beat position from a series of onsets. Its Tap input takes the event output of another gesture.
- Ribbon: Slides, touches and taps on a touch strip.
- Roll: Calculates the roll orientation angle from full IMU (9-DOF) sensor data.
- Segmenter: Cuts a signal into phrases, with their start, their end and their duration.
- Shake: Measures the intensity of a shaking gesture using accelerometer data.
- Spin (1D, 3D): Counts the turns of a device from the rate of a gyroscope.
- Stillness: Detects that a performer or a device stops moving.
- Sweep: Detects large and quick changes of a continuous signal, such as an arm that drops or a fader thrown to one end.
- Tilt: Calculates the tilt orientation angle from full IMU sensor data.
- Tilt Roll: Tilt and roll from an accelerometer alone.
- Touch Array Gestures: Touch averages, brush and rub on an array of touch sensors.

# Events and states

The gesture processes run once per message on their inputs (Button Processor, Gesture Recognizer, Roll, Shake and Tilt run continuously). They have two kinds of outputs:

- A state (Level, Falling, Tempo) always has a value, and the process sends it continuously.
- An event (Jab, Sweep, Strike, Onset, Start, End) sends one value when something happens, and nothing the rest of the time. Send it to an address that a trigger watches, or connect it to another process (a Jab to the Tap input of Rhythm Tracker, for example).

# Sweep or Jab

Both processes watch a short window of a signal and send one value per gesture, positive for a movement up and negative for a movement down. They read different signals:

- Jab reads acceleration. It fires when the range of the window (highest minus lowest value) goes above the threshold, and it treats a swing out and back as one gesture. Use it for punches in the air and flicks of the wrist.
- Sweep reads a position (an angle, a distance, a slider). It fires when the signal has travelled more than the threshold from the lowest or the highest value of the window, and it treats a movement up and the movement down that follows as two gestures. Use it for an arm that drops, a fader thrown to one end or a step towards a distance sensor.

| | Jab | Sweep |
|---|---|---|
| Signal | Acceleration, one to three axes | Position, one value |
| Window | Samples | Milliseconds |
| Out and back | One event | Two events |
| Built-in smoothing | No | Smoothing (ms) |
| Choice of direction | Sign of the event | Direction (Both, Up or Down), or sign of the event |
| Ready again when | The range of the window is back to the threshold or less | The change is back to half of the threshold or less |

Example: the elevation of an arm (in degrees) feeds a Sweep with Threshold at 54, Window at 600 ms, Smoothing at 120 ms, Min interval at 1500 ms and Direction on Down. The process sends one negative value each time the arm drops, and none when it rises.

The guide in puara-gestures (`docs/sweep.md`) gives measured delays and more examples.
