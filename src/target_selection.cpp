
#include <target_selection.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

namespace {

   bool click_changed{false};
    // This function is used to recieve the points on mouse clicks. 
    // this is callback funtion for open cv mouse click function.
   void handle_click_event(int event, int x, int y, int /*flags*/, void* hold_click_coord_vec ){


        if (event != cv::EVENT_LBUTTONDOWN){
            return;
        };

        std::vector<cv::Point2f>*   points = static_cast<std::vector<cv::Point2f>*> (hold_click_coord_vec);

        //points->push_back(cv::Point2f{x,y});
        points->emplace_back(x,y);
        click_changed=true;
    };
}


//function to get the clicked points and calculate the hull
std::vector<cv::Point2f> select_target_hull(cv::Mat& image){

    std::string window_name="Select Target: ";

    // separate the selected points and the computed hull
    std::vector<cv::Point2f> clicked_points;
    std::vector<cv::Point2f> computed_hull;
    cv::Mat preview_image; 

    cv::namedWindow(window_name, cv::WINDOW_AUTOSIZE);

    cv::setMouseCallback(
        window_name,
        handle_click_event,
        &clicked_points
    );


    // get points and draw them within a while loop
    while (true){

        // if there is a new click, then re-draw the points on a fresh copy of the original image.
        if (click_changed){

            preview_image = image.clone();
            
            // re-draw the points
            for ( cv::Point point : clicked_points) {
                cv::circle( preview_image, point, 4, cv::Scalar{0, 255, 0}, cv::FILLED, cv::LINE_AA );
            }
            click_changed =false;
        }

        // now calculate the convex hull in this section from the vector of points
        // Recalculate the hull from the current set of clicks.
        computed_hull.clear();

        if (clicked_points.size() >= 3) {
            cv::convexHull(clicked_points, computed_hull);
        }

        // Show the resulting polygon.
        if (computed_hull.size() >= 3) {
            std::vector<std::vector<cv::Point2f>> contours{computed_hull};  // polygon needs a vector of vectors to draw mulptiple polygons. 
                                                                          // we have only one.
            cv::polylines( preview_image, contours, true, cv::Scalar{255, 220, 0}, 2, cv::LINE_AA
            );
        }

        // Show each clicked boundary point.
        for (cv::Point point : clicked_points) {
            cv::circle(preview_image, point, 4, cv::Scalar{0, 255, 0}, cv::FILLED, cv::LINE_AA);
        }

        // Display brief selection instructions.
        cv::putText(
            preview_image,
            "Click boundary | Enter: confirm | R: clear | Esc: cancel",
            cv::Point{10, 25},
            cv::FONT_HERSHEY_SIMPLEX,
            0.5,
            cv::Scalar{0, 255, 255},
            1,
            cv::LINE_AA
        );

        // Display brief selection instructions.
        cv::putText(
            preview_image,
            "Click boundary | Enter: confirm | R: clear | Esc: cancel",
            cv::Point{10, 25},
            cv::FONT_HERSHEY_SIMPLEX,
            0.5,
            cv::Scalar{0, 255, 255},
            1,
            cv::LINE_AA
        );

        cv::imshow(window_name, preview_image);

        // this wait enables collecting clicks on the window
        int key = cv::waitKey(20);

        if (key== 'r' || key=='R'){
            clicked_points.clear();
            click_changed = true;
        }

        if ( (key== 13 || key==10) &&
            computed_hull.size()>=3 &&
            cv::contourArea(computed_hull) >0 ){

                break;
            }

        // Cancel through Esc or the window close button.
        if (key == 27 || cv::getWindowProperty(window_name, cv::WND_PROP_VISIBLE) < 1.0) 
        {
            computed_hull.clear();
            break;
        }

    }

    // Unregister the callback before its point collection leaves scope.
    cv::setMouseCallback(window_name, nullptr, nullptr);
    cv::destroyWindow(window_name);

    return computed_hull;

}
