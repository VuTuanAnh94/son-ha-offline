/****************************************************************************
Copyright (c) 2015-2016 Chukong Technologies Inc.
Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 
http://www.cocos2d-x.org

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
****************************************************************************/
package com.sonha.offline;

import android.os.Bundle;
import android.os.Environment;
import org.cocos2dx.lib.Cocos2dxActivity;
import android.os.Build;
import android.view.WindowManager;
import android.view.WindowManager.LayoutParams;

import android.os.BatteryManager;
import android.content.Intent;
import android.content.IntentFilter;
import android.app.Activity;
import android.net.Uri;
import android.provider.Settings;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import android.content.Context;
import android.net.ConnectivityManager;
import android.net.NetworkCapabilities;
import android.net.NetworkInfo;



public class AppActivity extends Cocos2dxActivity {

    private static final int REQUEST_EXPORT_SAVE = 7101;
    private static final int REQUEST_IMPORT_SAVE = 7102;
    private static String exportTemporaryPath;

    public static native void nativeImportSaveFromPath(String temporaryPath);
    public static native void nativePrepareExportSave();

    public static String getStoragePath() {
        Cocos2dxActivity activity = (Cocos2dxActivity)Cocos2dxActivity.getContext();
        return activity.getFilesDir().getAbsolutePath();
        //return activity.getCacheDir().getAbsolutePath();
    }

    public static String getExternalFilesPath() {
        Cocos2dxActivity activity = (Cocos2dxActivity)Cocos2dxActivity.getContext();
        java.io.File externalFiles = activity.getExternalFilesDir(null);
        return externalFiles != null
            ? externalFiles.getAbsolutePath()
            : activity.getFilesDir().getAbsolutePath();
    }
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.setEnableVirtualButton(false);
        super.onCreate(savedInstanceState);
        // Workaround in https://stackoverflow.com/questions/16283079/re-launch-of-activity-on-home-button-but-only-the-first-time/16447508
        if (!isTaskRoot()) {
            // Android launched another instance of the root activity into an existing task
            //  so just quietly finish and go away, dropping the user back into the activity
            //  at the top of the stack (ie: the last state of this task)
            // Don't need to finish it again since it's finished in super.onCreate .

            return;
        }
        // Make sure we're running on Pie or higher to change cutout mode
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.P) {
            // Enable rendering into the cutout area
            WindowManager.LayoutParams lp = getWindow().getAttributes();
            lp.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
            getWindow().setAttributes(lp);
        }
        if (Build.VERSION.SDK_INT >= 30 &&
            !Environment.isExternalStorageManager()) {
            Intent intent = new Intent(
                Settings.ACTION_MANAGE_APP_ALL_FILES_ACCESS_PERMISSION);
            intent.setData(Uri.parse("package:" + getPackageName()));
            startActivity(intent);
        }
        // DO OTHER INITIALIZATION BELOW
    }

    // Them ham nay de lay mac pin hien tai cua thiet bu (tra ve phan tram tu 0 den 100)
    public static float getBatteryLevel() {
        Intent batteryIntent = getContext().registerReceiver(null,
                new IntentFilter(Intent.ACTION_BATTERY_CHANGED));
        if (batteryIntent == null) {
            return 50.0f; // Giáa tri mac dinh neu khong lay duoc
        }
        int level = batteryIntent.getIntExtra(BatteryManager.EXTRA_LEVEL, -1);
        int scale = batteryIntent.getIntExtra(BatteryManager.EXTRA_SCALE, -1);
        if (level == -1 || scale == -1) {
            return 50.0f;
        }
        return ((float) level / (float) scale) * 100.0f;
    }

    public static int getAndroidVersion() {
        return Build.VERSION.SDK_INT; // Lay ss phien ban Android (vi d?: 30 cho Android 11)
    }

    public static boolean isConnectedToInternet() {
        ConnectivityManager manager =
            (ConnectivityManager) getContext().getSystemService(
                Context.CONNECTIVITY_SERVICE);
        if (manager == null) {
            return false;
        }
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
            android.net.Network network = manager.getActiveNetwork();
            if (network == null) {
                return false;
            }
            NetworkCapabilities capabilities =
                manager.getNetworkCapabilities(network);
            return capabilities != null &&
                capabilities.hasCapability(
                    NetworkCapabilities.NET_CAPABILITY_INTERNET);
        }
        NetworkInfo info = manager.getActiveNetworkInfo();
        return info != null && info.isConnected();
    }

    public static boolean isConnectionTypeFast() {
        ConnectivityManager manager =
            (ConnectivityManager) getContext().getSystemService(
                Context.CONNECTIVITY_SERVICE);
        if (manager == null) {
            return false;
        }
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
            android.net.Network network = manager.getActiveNetwork();
            NetworkCapabilities capabilities =
                network == null ? null : manager.getNetworkCapabilities(network);
            return capabilities != null &&
                (capabilities.hasTransport(NetworkCapabilities.TRANSPORT_WIFI) ||
                 capabilities.hasTransport(NetworkCapabilities.TRANSPORT_ETHERNET));
        }
        NetworkInfo info = manager.getActiveNetworkInfo();
        return info != null && info.getType() == ConnectivityManager.TYPE_WIFI;
    }

    public static boolean isConnectionTypeMobile() {
        ConnectivityManager manager =
            (ConnectivityManager) getContext().getSystemService(
                Context.CONNECTIVITY_SERVICE);
        if (manager == null) {
            return false;
        }
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
            android.net.Network network = manager.getActiveNetwork();
            NetworkCapabilities capabilities =
                network == null ? null : manager.getNetworkCapabilities(network);
            return capabilities != null &&
                capabilities.hasTransport(NetworkCapabilities.TRANSPORT_CELLULAR);
        }
        NetworkInfo info = manager.getActiveNetworkInfo();
        return info != null &&
            info.getType() == ConnectivityManager.TYPE_MOBILE;
    }

    public static void exportSaveWithPicker(String temporaryPath) {
        exportTemporaryPath = temporaryPath;
        final Activity activity = (Activity) Cocos2dxActivity.getContext();
        activity.runOnUiThread(new Runnable() {
            @Override
            public void run() {
                Intent intent = new Intent(Intent.ACTION_CREATE_DOCUMENT);
                intent.addCategory(Intent.CATEGORY_OPENABLE);
                intent.setType("application/octet-stream");
                intent.putExtra(Intent.EXTRA_TITLE, "SonHaOffline_Backup.sav");
                activity.startActivityForResult(intent, REQUEST_EXPORT_SAVE);
            }
        });
    }

    public static void exportSaveWithPicker() {
        nativePrepareExportSave();
    }

    public static void importSaveWithPicker() {
        final Activity activity = (Activity) Cocos2dxActivity.getContext();
        activity.runOnUiThread(new Runnable() {
            @Override
            public void run() {
                Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
                intent.addCategory(Intent.CATEGORY_OPENABLE);
                intent.setType("*/*");
                activity.startActivityForResult(intent, REQUEST_IMPORT_SAVE);
            }
        });
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (resultCode != Activity.RESULT_OK || data == null ||
            data.getData() == null) {
            return;
        }

        Uri uri = data.getData();
        if (requestCode == REQUEST_EXPORT_SAVE) {
            copyFileToUri(exportTemporaryPath, uri);
        } else if (requestCode == REQUEST_IMPORT_SAVE) {
            String temporaryPath =
                new File(getCacheDir(), "SonHaOffline_Import.sav").getAbsolutePath();
            if (copyUriToFile(uri, temporaryPath)) {
                nativeImportSaveFromPath(temporaryPath);
            }
        }
    }

    private boolean copyFileToUri(String sourcePath, Uri targetUri) {
        InputStream input = null;
        OutputStream output = null;
        try {
            input = new FileInputStream(sourcePath);
            output = getContentResolver().openOutputStream(targetUri, "w");
            if (output == null) {
                return false;
            }
            byte[] buffer = new byte[8192];
            int read;
            while ((read = input.read(buffer)) != -1) {
                output.write(buffer, 0, read);
            }
            output.flush();
            return true;
        } catch (Exception ignored) {
            return false;
        } finally {
            try {
                if (input != null) input.close();
                if (output != null) output.close();
            } catch (Exception ignored) {
            }
        }
    }

    private boolean copyUriToFile(Uri sourceUri, String targetPath) {
        InputStream input = null;
        OutputStream output = null;
        try {
            input = getContentResolver().openInputStream(sourceUri);
            if (input == null) {
                return false;
            }
            output = new FileOutputStream(targetPath);
            byte[] buffer = new byte[8192];
            int read;
            while ((read = input.read(buffer)) != -1) {
                output.write(buffer, 0, read);
            }
            output.flush();
            return true;
        } catch (Exception ignored) {
            return false;
        } finally {
            try {
                if (input != null) input.close();
                if (output != null) output.close();
            } catch (Exception ignored) {
            }
        }
    }

}
