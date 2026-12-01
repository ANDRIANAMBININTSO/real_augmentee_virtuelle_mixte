#import <AVFoundation/AVFoundation.h>

int main() {
    @autoreleasepool {
        AVCaptureDeviceDiscoverySession *s = [AVCaptureDeviceDiscoverySession
            discoverySessionWithDeviceTypes:@[
                AVCaptureDeviceTypeBuiltInWideAngleCamera,
                AVCaptureDeviceTypeContinuityCamera,
                AVCaptureDeviceTypeExternal]
            mediaType:AVMediaTypeVideo
            position:AVCaptureDevicePositionUnspecified];

        // Laisse le temps à l'iPhone d'apparaître
        [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:4.0]];

        int i = 0;
        for (AVCaptureDevice *d in s.devices) {
            NSLog(@"[%d] %@", i++, d.localizedName);
        }
    }
    return 0;
}