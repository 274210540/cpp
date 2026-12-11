#include <iostream>
using namespace std;

class FrameCounter {
public:
  void incrementFrameCount() { frame_count++; }
  int getFrameCount() { return frame_count; }
  void resetFrameCount() { frame_count = 0; }

private:
  int frame_count = 0;
};

class camera {
public:
  virtual void handleFrame() = 0;
  void processFrame() {
    handleFrame();
    frame_counter.incrementFrameCount();
  }
  void resetFrameCount() { frame_counter.resetFrameCount(); }
  void getFrameCount() { cout << frame_counter.getFrameCount() << endl; }

private:
  FrameCounter frame_counter;
};

class ColorCamera : public camera {
  void handleFrame() override { cout << "ColorCamera handleFrame" << endl; }
};

class DepthCamera : public camera {
  void handleFrame() override { cout << "DepthCamera handleFrame" << endl; }
};

void feedFrame(camera &camera) { camera.processFrame(); }
int main() {
  ColorCamera color_camera;
  DepthCamera depth_camera;
  feedFrame(color_camera);
  feedFrame(color_camera);
  feedFrame(depth_camera);
  color_camera.resetFrameCount();
  color_camera.getFrameCount();
  depth_camera.getFrameCount();
  return 0;
}
