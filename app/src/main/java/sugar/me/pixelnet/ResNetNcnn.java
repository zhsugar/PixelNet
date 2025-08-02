package sugar.me.pixelnet;

import android.content.res.AssetManager;
import android.graphics.Bitmap;

public class ResNetNcnn {
    static {
        System.loadLibrary("resnet50ncnn_jni");
    }
    public native int loadModel(AssetManager mgr);
    public native void releaseModel();
    public native String classify(Bitmap bitmap);
}