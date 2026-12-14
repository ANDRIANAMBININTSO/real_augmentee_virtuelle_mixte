#include "detection.hpp"
#include <iostream>


namespace detection {

    vector<Point2f> sortCorners(vector<Point2f>& pts, vector<Point2f>& prevPts) {
        vector<Point2f> sorted(4);
        double minSum = 1e18, maxSum = -1e18, minDiff = 1e18, maxDiff = -1e18;
        for (const Point2f& p : pts) {
            double sum = p.x + p.y;    // petit en haut à gauche, grand en bas à droite
            double diff = p.y - p.x;   // petit en haut à droite, grand en bas à gauche
            if (sum < minSum)   { minSum = sum;   sorted[0] = p; }  // haut-gauche
            if (diff < minDiff) { minDiff = diff; sorted[1] = p; }  // haut-droit
            if (sum > maxSum)   { maxSum = sum;   sorted[2] = p; }  // bas-droit
            if (diff > maxDiff) { maxDiff = diff; sorted[3] = p; }  // bas-gauche
        }
        prevPts = sorted;          
        return sorted;
    }

    
    vector<Point2f> findCorners(const vector<Point>& contour, vector<Point2f>& prevPts) {
    // on simplifie le contour en polygone : une feuille doit donner 4 sommets
        vector<Point> approx;
        approxPolyDP(contour, approx, 0.02 * arcLength(contour, true), true);
        
        vector<Point2f> pts;
        if (approx.size() == 4 && isContourConvex(approx)) {
            for (const Point& p : approx) {
                pts.push_back(Point2f(p));
            }
        } else {
            // contour bruité : on se rabat sur le rectangle orienté qui l'englobe (toujours 4 coins)
            Point2f box[4];
            minAreaRect(contour).points(box);
            pts.assign(box, box + 4);
        }
        return sortCorners(pts, prevPts);
    }

    
    Mat segmentSheet(const Mat& frame){
        Mat grey, blurred, binary;
        cvtColor(frame, grey, COLOR_BGR2GRAY);
        GaussianBlur(grey, blurred, Size(9,9), 0);
        threshold(blurred, binary, 0, 255, THRESH_BINARY | THRESH_OTSU);
        // pour tricher
        //threshold(blurred, binary, 100, 255, THRESH_BINARY);
        return binary;
    }

    bool findLargestContour(const Mat& binary, vector<Point>& largest){
        vector<vector<Point>> contours;
        findContours(binary, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
        double maxArea = 0.0;
        for (const auto& c: contours){
            Rect r = boundingRect(c);
            bool touchesBorder = r.x <= 0.0 || r.y <= 0.0 || r.x + r.width >= binary.cols || r.y + r.height >= binary.rows;
            double area = contourArea(c);
            if(area > maxArea && !touchesBorder){
                maxArea = area;
                largest = c;
            }
        }
        return maxArea > 0.0;
    }
    void drawSheet(Mat& frame, const vector<Point2f>& corners){
        vector<Point> quad(corners.begin(), corners.end());
        polylines(frame, quad, true, Scalar(0,0,255), 2);
        for (int i=0; i<4; i++){
            circle(frame, corners[i], 6, Scalar(0,255,255), FILLED);
            putText(frame, to_string(i), corners[i] + Point2f(8,-8),FONT_HERSHEY_SIMPLEX, 0.8, Scalar(0,255,255),2);
        }
    }
}

namespace detection_amelioree{
    bool premiereframe = true;
    bool feuilletrouvee;
    vector<Point> prevLargest;
    vector<Point2f> prevCorners(4);

    Mat segmentSheet(const Mat& frame){
        if (prevLargest.empty()) {
            prevLargest = {
                Point(0, 0),                           // haut-gauche
                Point(frame.cols - 1, 0),              // haut-droit
                Point(frame.cols - 1, frame.rows - 1), // bas-droit
                Point(0, frame.rows - 1)               // bas-gauche
            };
        }
        Mat blur, edges;
        GaussianBlur(frame, blur, Size(5,5), 1.4);
        Canny(blur, edges, 100, 200);

        // fermeture : referme les coupures sans trop épaissir les bords
        Mat kernel = getStructuringElement(MORPH_ELLIPSE, Size(3,3));
        morphologyEx(edges, edges, MORPH_CLOSE, kernel, Point(-1,-1), 2);

        return edges;
    }

    bool findLargestContour(const Mat& edges, vector<Point>& largest){
        vector<vector<Point>> contours;
        findContours(edges, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

        const double minArea          = 0.02 * edges.cols * edges.rows;
        const double maximumArea          = 0.65 * 800 * 600;
        const double ratioA4          = 297.0 / 210.0; // ratio A4
        const double ratioTol         = 1.0;  // tolérance
        const double minRectangularity = 0.05; // aire contour / aire rectangle orienté

        double maxArea = 0.0;
        for (const auto& c : contours) {
            if (c.size() < 4) continue;

            double area = contourArea(c);
            if (area < minArea) continue;
            if (area > maximumArea) continue;
            // Rejet si le contour touche le bord de l'image
            Rect r = boundingRect(c);
            bool touchesBorder = r.x <= 0 || r.y <= 0 || r.x + r.width >= edges.cols || r.y + r.height >= edges.rows;
            if (touchesBorder) continue;

            // Ratio et rectangularité, dans le repère de la feuille
            RotatedRect rr = minAreaRect(c);
            double w = max(rr.size.width, rr.size.height);
            double h = min(rr.size.width, rr.size.height);
            if (h < 1.0) continue;

            if (abs(w / h - ratioA4) > ratioTol) continue;
            //if (area / (w * h) < minRectangularity) continue;

            if (area > maxArea) {
                maxArea = area;
                largest = c;
                prevLargest = largest;
            }
        }
        
        if (maxArea > 0.0){
            feuilletrouvee = true;
        }
        else{
            feuilletrouvee = false;
            largest = prevLargest;
            premiereframe = true;
        }
        return feuilletrouvee;
    }
    vector<Point2f> findCorners(const vector<Point>& largest){
        vector<Point> approx;
        approxPolyDP(largest, approx, 0.02 * arcLength(largest, true), true);

        vector<Point2f> pts;
        if (approx.size() == 4 && isContourConvex(approx)) {
            for (const Point& p : approx)
                pts.push_back(Point2f(p));
        }
        else {
            // contour bruité : on garde le rectangle englobant
            Point2f box[4];
            minAreaRect(largest).points(box);
            pts.assign(box, box + 4);
        }

        // centre des 4 points
        Point2f c(0, 0);
        for (const Point2f& p : pts) c += p;
        c *= 0.25f;

        // tri par angle autour du centre : 4 points distincts, toujours le même sens
        std::sort(pts.begin(), pts.end(), [&c](const Point2f& a, const Point2f& b){
            return std::atan2(a.y - c.y, a.x - c.x) < std::atan2(b.y - c.y, b.x - c.x);
        });
        vector<Point2f> sorted = pts;

        if (premiereframe) {
            // point de départ : le plus petit x+y (haut-gauche)
            int start = 0;
            for (int i = 1; i < 4; i++)
                if (sorted[i].x + sorted[i].y < sorted[start].x + sorted[start].y)
                    start = i;

            std::rotate(sorted.begin(), sorted.begin() + start, sorted.end());
            premiereframe = false;
        }
        else {
            // rattachement à la frame précédente
            int bestShift = 0;
            double bestCost = 1e18;

            for (int shift = 0; shift < 4; shift++) {
                double cost = 0;
                for (int i = 0; i < 4; i++) {
                    Point2f d = sorted[(i + shift) % 4] - prevCorners[i];
                    cost += d.x * d.x + d.y * d.y;
                }
                if (cost < bestCost) { bestCost = cost; bestShift = shift; }
            }

            std::rotate(sorted.begin(), sorted.begin() + bestShift, sorted.end());
        }

        for (int i = 0; i < 4; i++)
            prevCorners[i] = sorted[i];

        return sorted;
    }
    void drawSheet(Mat& frame, const vector<Point2f>& corners){
        vector<Point> quad(corners.begin(), corners.end());
        polylines(frame, quad, true, Scalar(0,0,255), 2);
        for (int i=0; i<4; i++){
            circle(frame, corners[i], 6, Scalar(0,255,255), FILLED);
            putText(frame, to_string(i), corners[i] + Point2f(8,-8),FONT_HERSHEY_SIMPLEX, 0.8, Scalar(0,255,255),2);
        }
    }
}
