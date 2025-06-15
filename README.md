# Summary
SonoMerge is C++ software enabling a reliable, real-time (30Hz), calibrated, and easy to set up system for multi-modal ultrasound data capture. The package allows for synchronized capture of ultrasound video, 6 DOF pose  of the probe (rotation/translation), gyroscope data, accelerometer data and patient-probe interaction forces as well as a depth map, stereo infrared video, and monocular RGB stream of the scan area. This is all accomplished using equipment with a small physical footprint including the: [Intel RealSense D435](https://www.intelrealsense.com/depth-camera-d435/) camera, [Philips Lumify probe](https://www.philips.co.uk/healthcare/sites/lumify/transducers), a 6-axis force sensor developed in [1](https://ieeexplore.ieee.org/abstract/document/10542375), a router, portable tablet and laptop.

# Author & Contact Information

*Name:* Alexandre L. Banks Gadbois

*Email:* alexandre_banksgadbois@hms.harvard.edu

*Affiliations:* Harvard University, University of British Columbia, University of Oxford

# Installation

# Modalities
SonoMerge leverages multi-threading to provide synchronized tracking and recording (at ~30 Hz) of the following modalities (detailed list):

- Ultrasound Video — 24-bit RGB, 1280x800 (low-latency screencast of Philips app on portable tablet)
- 6 DOF Ultrasound Probe Pose — 4x4 homogeneous transformation, translation in meters (tracked with 4 retroreflective IR markers) 
- 3-axis Gyroscope + 3-axis Accelerometer — 6x1 vector of raw IMU readings (from [ASM330LHHTR IMU](https://www.st.com/resource/en/datasheet/asm330lhh.pdf))
- 3-axis Force — 3x1 vector of force at probe tip (from sensor developed in [1](https://ieeexplore.ieee.org/abstract/document/10542375))
- Depth map — 16-bit, 848x480, use pythonscripts -> depthVideoViewer_16Bit.py to view depth (captured with Intel RealSense D435)
- Stereo Infrared — 2x8-bit grayscale, 2x848x480 (from left/right cameras of the Intel RealSense D435)
- Monocular RGB — 24-bit RGB, 848x480 (from left/right cameras of the Intel RealSense D435)

The IR and RGB cameras have been calibrated. All pose data is w.r.t. the left IR camera on the RealSense. Below is an image of relevant transformations in tracking the ultrasound probe pose. SonoMerge tracks the cam_T_appendage homogeneous transformation (the tracking appendage w.r.t. the left IR camera) by tracking 4 retroreflective NDI markers using the two IR cameras in the Intel RealSense. This is done through stereo triangulation combined with the pose estimation algorithm in [2](https://ieeexplore.ieee.org/document/10522652). The appendange_T_probe transformation is a static transformation that gives the probe tip w.r.t. the appendage and is given by appendange_T_probe=[1,0,0,0.005;0,1,0,-0.16304;0,0,1,-0.005;0,0,0,1].

![Important Transformations](https://github.com/AlexandreBanks6/SonoMerge/blob/main/DemoImages/ImportantTransformations.png)

# Data Capture Directory Organization

# Instructions to Run

# Detailed Code Descriptions

# Device Compatibility
# Changing Settings
# Pose and Force Estimation Accuracy
# Camera Calibration
# Examples
# License
