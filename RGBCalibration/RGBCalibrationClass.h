#pragma once
//Includes
#include <opencv2/core/core.hpp>
#include <opencv2/calib3d/calib3d.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>

#include <vector>
#include <string>
#include <stdio.h>
#include <iostream>

#include "RealSense.h"

const int MINIMUM_NUM_CHECKERBOARDS = 10;

class RGBCalibrationClass
{
public:
	// Constructor: Set board dimensions and square size
	RGBCalibrationClass(int board_width, int board_height, float square_size, std::string chessboard_filepath);
	
	//Destructor
	~RGBCalibrationClass();

	//Adds a pair of calibration images
	bool addCalibrationImages(const cv::Mat& rgb_image);

	// Perform the stereo calibration
	bool calibrate();

	//Save the calibration
	void saveCalibration(const std::string& filename);


private:
	int _board_width, _board_height;
	float _square_size;
	std::string _chessboard_filepath;
	int _chessboard_num;

	//Vector of vectors of corresponding left/right images points
	std::vector<std::vector<cv::Point2f>> _rgb_image_points;

	//Vector of vectors of the object points (3D chessboard points)
	std::vector<std::vector<cv::Point3f>> _object_points;

	//Camera Calibration coefficients
	cv::Mat _rgb_camera_mat, _rgb_dist;
	std::vector<cv::Mat> _rgb_rvec, _rgb_tvec;
	double _calibration_error;


	void prepareObjectPoints(); //Depending on the size of the left_image_points, we create vector of vector of checkerboard points
};

