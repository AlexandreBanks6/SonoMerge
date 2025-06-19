#include "RGBCalibrationClass.h"


//Constructor to init the checkerboard parameters
RGBCalibrationClass::RGBCalibrationClass(int board_width, int board_height, float square_size,std::string chessboard_filepath) :
    _board_width(board_width), _board_height(board_height), _square_size(square_size), _chessboard_filepath(chessboard_filepath)
{
    _chessboard_num = 0; //Counter that is used to track chessboard photos used for calibration
}

RGBCalibrationClass::~RGBCalibrationClass()
{
    cv::destroyAllWindows();
}

bool RGBCalibrationClass::addCalibrationImages(const cv::Mat& rgb_image)
{
    //Checks if the images are empty
    if (rgb_image.empty()) {
        std::cout << "Error: Empty calibration image." << std::endl;
        return false;
    }

    //Now we search the checkerboards for corners, and add it to our image points lists
    std::vector<cv::Point2f> corners_rgb;
    cv::Size board_size(_board_width, _board_height);
    cv::Mat grayscale_image;
    //Converts to grayscale
    cv::cvtColor(rgb_image.clone(), grayscale_image,cv::COLOR_BGR2GRAY);
    //Finding the chessboard corners
    bool found_rgb = cv::findChessboardCorners(grayscale_image, board_size, corners_rgb, cv::CALIB_CB_ADAPTIVE_THRESH | cv::CALIB_CB_FILTER_QUADS);
    if (found_rgb)
    {
        //Subpix the corners
        cv::cornerSubPix(grayscale_image, corners_rgb, cv::Size(5, 5), cv::Size(-1, -1),
            cv::TermCriteria(cv::TermCriteria::EPS | cv::TermCriteria::MAX_ITER, 500, 0.001));

        //Push the corresponding corner points to the image points objects
        _rgb_image_points.push_back(corners_rgb);

        //Draws corners onto images
        cv::Mat rgb_new = rgb_image.clone();      

        cv::drawChessboardCorners(rgb_new, board_size, corners_rgb, found_rgb);

        //Saves the images
        std::string image_filepath = _chessboard_filepath + "\\withoutcorners\\Frame_" + std::to_string(_chessboard_num) + ".png";

        std::string image_withcorners_filepath = _chessboard_filepath + "\\withcorners\\Frame_" + std::to_string(_chessboard_num) + ".png";

        cv::imwrite(image_filepath, rgb_image);

        cv::imwrite(image_withcorners_filepath, rgb_new);

        //Shows the left/right chessboard corners
        cv::imshow("Left Checkerboard", rgb_new);
        cv::waitKey(1);


        //Prints and Increments the chessboard number
        std::cout << "Chessboard Number: " + std::to_string(_chessboard_num) << std::endl;
        _chessboard_num++;


        return true;
    }
    else
    {
        std::cout << "Didn't get chessboard images." << std::endl;
        return false;    
    }


}


void RGBCalibrationClass::prepareObjectPoints() {
    _object_points.clear();
    std::vector<cv::Point3f> objP;

    for (int i = 0; i < _board_height; i++) {
        for (int j = 0; j < _board_width; j++) {
            objP.emplace_back((float)j * _square_size, (float)i * _square_size, 0);
        }
    }

    for (size_t i = 0; i < _rgb_image_points.size(); i++) {
        _object_points.push_back(objP);
    }
}

bool RGBCalibrationClass::calibrate()
{
    if (_rgb_image_points.size() < MINIMUM_NUM_CHECKERBOARDS) {
        std::cout << "Error: Not enough valid calibration images." << std::endl;
        return false;
    }

    //Creates the corresponding point object
    prepareObjectPoints();

    //Does mono calibration for each IR camera to seed stereo calibration
    cv::calibrateCamera(_object_points, _rgb_image_points, cv::Size(REALSENSE_WIDTH, REALSENSE_HEIGHT),
        _rgb_camera_mat, _rgb_dist, _rgb_rvec, _rgb_tvec);

    double sum_error = 0;
    int total_points = 0;
    for (size_t i = 0; i < _object_points.size(); i++)
    {
        std::vector<cv::Point2f> img_points_projected;
        cv::projectPoints(_object_points[i], _rgb_rvec[i], _rgb_tvec[i], _rgb_camera_mat, _rgb_dist, img_points_projected);
        double err = cv::norm(_rgb_image_points[i], img_points_projected, cv::NORM_L2);
        sum_error += (err * err); //squared part
        int n = img_points_projected.size();
        total_points += n; //N part of RMSE
    }
    _calibration_error = cv::sqrt(sum_error / total_points);


    std::cout << "RMS Reprojection Error (pix): " << _calibration_error << std::endl;


    return true;

}

void RGBCalibrationClass::saveCalibration(const std::string& filename)
{
    cv::FileStorage fs1(filename, cv::FileStorage::WRITE);
    fs1 << "mat" << _rgb_camera_mat;
    fs1 << "dist" << _rgb_dist;
    fs1 << "rvecs" << _rgb_rvec;
    fs1 << "tvecs" << _rgb_tvec;
    fs1 << "CalibError" << _calibration_error;
    fs1.release();
    std::cout << "Calibration Saved To: " << filename << std::endl;
}