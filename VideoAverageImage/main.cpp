#include <opencv2/opencv.hpp>
#include <iostream>
#include <thread>
#include <vector>

// test vid: C:\Users\blais\Downloads\IDontGiveAPluh.mp4

void processFrames(cv::VideoCapture& cap, cv::Mat& averageFrame, int& frameCount, double resizeFactor = 1)
{
	cv::Mat frame;

	while (true)
	{
		cap >> frame;
		if (frame.empty())
		{
			break;
		}

		if (resizeFactor < 1)
		{
			cv::resize(frame, frame, cv::Size(frame.cols * resizeFactor, frame.rows * resizeFactor));
		}

		cv::accumulate(frame, averageFrame);
		frameCount++;
	}
}

int main()
{
	std::string filename;
	double resizeFactor = 0;

	while (filename.empty())
	{
		std::cout << "Video filename: ";
		std::getline(std::cin, filename);
		if (filename.empty())
		{
			std::cout << "ERROR: empty filename. Please try again." << std::endl;
		}
	}

	std::cout << "Resize factor (0 < factor <= 1): ";
	std::cin >> resizeFactor;
	if (resizeFactor <= 0 || resizeFactor > 1)
	{
		std::cout << "ERROR: Invalid resize factor. Set to 1 by default." << std::endl;
		resizeFactor = 1.0;
	}

	cv::VideoCapture cap(filename);

	if (!cap.isOpened())
	{
		std::cerr << "ERROR: Could not open video file: " << filename << std::endl;
		return -1;
	}

	cv::Mat averageFrame;
	int frameCount = 0;

	cv::Mat tempFrame;
	cap >> tempFrame;
	if (!tempFrame.empty())
	{
		cv::resize(tempFrame, tempFrame, cv::Size(tempFrame.cols * resizeFactor, tempFrame.rows * resizeFactor));
		averageFrame = cv::Mat::zeros(tempFrame.size(), CV_32FC3);
	}

	std::thread processingThread(processFrames, std::ref(cap), std::ref(averageFrame), std::ref(frameCount), resizeFactor);
	processingThread.join();

	if (frameCount > 0)
	{
		averageFrame /= frameCount;
	}

	averageFrame.convertTo(averageFrame, CV_8UC3);

	cv::namedWindow("Average Frame", cv::WINDOW_AUTOSIZE);
	cv::imshow("Average Frame", averageFrame);
	cv::waitKey(0);

	return 0;
}