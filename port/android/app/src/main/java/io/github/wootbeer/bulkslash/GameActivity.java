package io.github.wootbeer.bulkslash;

import android.app.AlertDialog;
import android.content.ActivityNotFoundException;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ShortcutInfo;
import android.content.pm.ShortcutManager;
import android.content.res.Configuration;
import android.graphics.Rect;
import android.graphics.drawable.Icon;
import android.net.Uri;
import android.os.Bundle;
import android.util.DisplayMetrics;
import android.util.Log;
import android.view.Display;
import android.view.InputDevice;
import android.view.KeyEvent;
import android.view.SurfaceHolder;
import android.view.View;
import android.view.WindowManager;

import org.libsdl.app.SDLActivity;
import org.libsdl.app.SDLSurface;

import java.util.Collections;

/**
 * SDL's activity with the game in it (libmain.so, from port/CMakeLists.txt). The static methods are called by
 * port/src/android/phone.c. Much of it is as in Orta Recomp, by the same author.
 */
public class GameActivity extends SDLActivity {
    private static final String TAG = "BulkSlash";
    private static boolean started;

    /** The chosen files, an address each line: copies them into the app. "ok:" and the image, or "error:" and why. */
    @SuppressWarnings("unused")
    public static String copyDisc(String addresses) {
        GameActivity activity = (GameActivity) mSingleton;
        if (activity == null) {
            return "error:The app is closing";
        }
        try {
            return "ok:" + DiscFiles.copy(activity, addresses.split("\n"));
        } catch (Exception e) {
            Log.w(TAG, "disc not copied", e);
            return "error:" + e.getMessage();
        }
    }

    /** A Vulkan driver (.zip or .so). "ok:" and the name of its folder, or "error:" and why. */
    @SuppressWarnings("unused")
    public static String installDriver(String address) {
        if (mSingleton == null) {
            return "error:the app is closing";
        }
        try {
            return "ok:" + GpuDriverInstaller.install(mSingleton, Uri.parse(address));
        } catch (Exception e) {
            Log.w(TAG, "driver not installed", e);
            return "error:" + e.getMessage();
        }
    }

    /** The game ends now, and a driver chosen in it is only used by a new process: this has one started. "ok:", or "error:" and why. */
    @SuppressWarnings("unused")
    public static String startAgain() {
        if (mSingleton == null) {
            return "error:the app is closing";
        }
        try {
            LogFiles.note(mSingleton, "is to start again");
            mSingleton.startActivity(new Intent(mSingleton, AgainActivity.class)
                    .addFlags(Intent.FLAG_ACTIVITY_NEW_TASK)
                    .putExtra(AgainActivity.AFTER, android.os.Process.myPid()));
            return "ok:";
        } catch (RuntimeException e) {
            Log.w(TAG, "can't start again", e);
            return "error:" + e.getMessage();
        }
    }

    /** Where the app's own libraries are, with libadrenotools' hooks. */
    @SuppressWarnings("unused")
    public static String nativeLibraryDir() {
        return mSingleton != null ? mSingleton.getApplicationInfo().nativeLibraryDir : "";
    }

    @Override
    protected void onCreate(Bundle state) {
        boolean crashed = false;
        if (!started) {
            started = true;
            crashed = LogFiles.newStart(this);
        }
        LogFiles.note(this, "created" + (state == null ? "" : ", again") + ", " + shape(getResources().getConfiguration()));
        super.onCreate(state);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        fastestScreen();
        addShortcut();
        if (crashed && !mBrokenLibraries) {
            offerLog();
        }
    }

    /** For the log: no more of it, since the whole has the mobile network and the language. */
    private static String shape(Configuration c) {
        return c.screenWidthDp + " x " + c.screenHeightDp + " dp, " + c.densityDpi + " dpi, orientation " + c.orientation
                + ", keyboard " + c.keyboard + ", mode " + Integer.toHexString(c.uiMode);
    }

    /** Many handhelds stay at 60 Hz unless an app asks for more. */
    private void fastestScreen() {
        Display display = getDisplay();
        if (display == null) {
            return;
        }
        Display.Mode now = display.getMode(), best = now;
        for (Display.Mode m : display.getSupportedModes()) {
            if (m.getPhysicalWidth() == now.getPhysicalWidth() && m.getPhysicalHeight() == now.getPhysicalHeight()
                    && m.getRefreshRate() > best.getRefreshRate()) {
                best = m;
            }
        }
        WindowManager.LayoutParams p = getWindow().getAttributes();
        p.preferredDisplayModeId = best.getModeId();
        getWindow().setAttributes(p);
    }

    /** Press long on the app's icon: Share log. */
    private void addShortcut() {
        ShortcutManager manager = getSystemService(ShortcutManager.class);
        if (manager == null) {
            return;
        }
        try {
            manager.setDynamicShortcuts(Collections.singletonList(new ShortcutInfo.Builder(this, "share_log")
                    .setShortLabel(getString(R.string.share_log))
                    .setIcon(Icon.createWithResource(this, R.mipmap.ic_launcher))
                    .setIntent(new Intent(Intent.ACTION_VIEW, null, this, ShareLogActivity.class))
                    .build()));
        } catch (RuntimeException e) {
            Log.w(TAG, "no shortcut", e);
        }
    }

    /** SDL starts the game when the window has the focus: not before this is closed. */
    private void offerLog() {
        mHasFocus = false;
        new AlertDialog.Builder(this, android.R.style.Theme_DeviceDefault_Dialog_Alert)
                .setTitle("The game closed unexpectedly")
                .setMessage("Share its log to help fix that? It has your device's model, its graphics driver and the "
                        + "game's messages, nothing personal.\n\nLater too: press long on the app's icon, then Share log.")
                .setPositiveButton("Share", (dialog, which) -> {
                    Intent share = LogFiles.shareIntent(this);
                    if (share != null) {
                        try {
                            startActivity(share);
                        } catch (ActivityNotFoundException e) {
                            Log.e(TAG, "nothing to share the log with", e);
                        }
                    }
                })
                .setNegativeButton("Not now", null)
                .show();
    }

    /** The game's variables are for one run: the next one needs a new process. */
    @Override
    protected void onDestroy() {
        boolean over = isFinishing();
        LogFiles.note(this, "destroyed, " + (over ? "over" : "not over") + ", changes " + Integer.toHexString(getChangingConfigurations()));
        super.onDestroy();
        if (over) {
            System.exit(0);
        }
    }

    @Override
    protected void onResume() {
        LogFiles.note(this, "to the front");
        super.onResume();
    }

    @Override
    protected void onPause() {
        LogFiles.note(this, "leaves the front");
        super.onPause();
    }

    @Override
    protected void onStop() {
        LogFiles.note(this, "not seen any more");
        super.onStop();
    }

    @Override
    public void onConfigurationChanged(Configuration now) {
        LogFiles.note(this, "changed, " + shape(now));
        super.onConfigurationChanged(now);
    }

    /** How large Android makes the picture, and how large the screen is. */
    @Override
    protected SDLSurface createSDLSurface(Context context) {
        return new SDLSurface(context) {
            @Override
            public void surfaceChanged(SurfaceHolder holder, int format, int width, int height) {
                Display.Mode mode = mDisplay.getMode();
                DisplayMetrics all = new DisplayMetrics();
                mDisplay.getRealMetrics(all);
                LogFiles.note(getContext(), "picture " + width + " x " + height + ", screen " + mode.getPhysicalWidth() + " x "
                        + mode.getPhysicalHeight() + " at " + mode.getRefreshRate() + " Hz, as the app sees it " + all.widthPixels
                        + " x " + all.heightPixels + ", " + all.densityDpi + " dpi");
                super.surfaceChanged(holder, format, width, height);
            }
        };
    }

    @Override
    public void onWindowFocusChanged(boolean focus) {
        super.onWindowFocusChanged(focus);
        if (focus) {
            hideBars();
        }
    }

    @Override
    public void onSystemUiVisibilityChange(int visibility) {
        super.onSystemUiVisibilityChange(visibility);
        if ((visibility & View.SYSTEM_UI_FLAG_HIDE_NAVIGATION) == 0 || (visibility & View.SYSTEM_UI_FLAG_FULLSCREEN) == 0) {
            hideBars();
        }
    }

    private void hideBars() {
        if (mFullscreenModeActive) {
            /* A thumb on the stick that goes over the edge isn't Android's Back */
            DisplayMetrics screen = new DisplayMetrics();
            getWindowManager().getDefaultDisplay().getRealMetrics(screen);
            getWindow().getDecorView().setSystemGestureExclusionRects(
                    Collections.singletonList(new Rect(0, 0, screen.widthPixels, screen.heightPixels)));
            getWindow().getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_STABLE);
        }
    }

    /** Android's Back opens and closes the settings, as F1 does. A pad's own Back goes to the game as it is. */
    @Override
    public boolean dispatchKeyEvent(KeyEvent event) {
        int source = event.getSource();
        boolean pad = (source & InputDevice.SOURCE_GAMEPAD) == InputDevice.SOURCE_GAMEPAD
                || (source & InputDevice.SOURCE_JOYSTICK) == InputDevice.SOURCE_JOYSTICK;
        if (event.getKeyCode() == KeyEvent.KEYCODE_BACK && !pad) {
            if (event.getAction() == KeyEvent.ACTION_UP) {
                onNativeKeyDown(KeyEvent.KEYCODE_F1);
                onNativeKeyUp(KeyEvent.KEYCODE_F1);
            }
            return true;
        }
        return super.dispatchKeyEvent(event);
    }

    /** SDL is in libmain.so too. */
    @Override
    protected String[] getLibraries() {
        return new String[] { "main" };
    }
}
