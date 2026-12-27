package io.github.wootbeer.bulkslash;

import android.app.ActivityManager;
import android.app.ApplicationExitInfo;
import android.content.ClipData;
import android.content.Context;
import android.content.Intent;
import android.content.pm.PackageInfo;
import android.net.Uri;
import android.os.Build;
import android.util.Log;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.nio.charset.StandardCharsets;
import java.text.SimpleDateFormat;
import java.util.Date;
import java.util.List;
import java.util.Locale;

/**
 * What a player can send when something is wrong: log.txt, android.txt, performance.txt and settings.txt of this run and of the one before,
 * and what Android says about how the last runs ended.
 */
final class LogFiles {
    private static final String TAG = "BulkSlash";
    private static final String[] FILES = { "log.txt", "android.txt", "performance.txt", "settings.txt" };
    private static final String BEFORE = "before-";
    private static final int MOST = 1 << 20;

    private LogFiles() {
    }

    /** What Android does with the app, into android.txt: why did it start again, how large is its picture? */
    static void note(Context context, String what) {
        File file = new File(context.getFilesDir(), "android.txt");
        if (file.length() > 50000) {
            return;
        }
        try (OutputStream out = new FileOutputStream(file, true)) {
            say(out, time(System.currentTimeMillis()) + "  " + what + "\n");
        } catch (IOException e) {
            Log.w(TAG, "not noted", e);
        }
    }

    /** Before the game writes its files anew: keeps the old ones. Did the last run crash? */
    static boolean newStart(Context context) {
        File dir = context.getFilesDir();
        for (String name : FILES) {
            File old = new File(dir, BEFORE + name);
            //noinspection ResultOfMethodCallIgnored
            old.delete();
            if (name.equals("settings.txt")) {
                continue;                       // it stays: the game reads it
            }
            //noinspection ResultOfMethodCallIgnored
            new File(dir, name).renameTo(old);
        }
        List<ApplicationExitInfo> ends = ends(context);
        File told = new File(dir, "crash_told");
        if (ends.isEmpty() || !crash(ends.get(0)) || ends.get(0).getTimestamp() <= told.lastModified()) {
            return false;
        }
        try (OutputStream out = new FileOutputStream(told)) {
            out.write('1');
        } catch (IOException e) {
            Log.w(TAG, "it will ask again", e);
        }
        return true;
    }

    private static boolean crash(ApplicationExitInfo end) {
        int why = end.getReason();
        return why == ApplicationExitInfo.REASON_CRASH || why == ApplicationExitInfo.REASON_CRASH_NATIVE
                || why == ApplicationExitInfo.REASON_ANR;
    }

    private static List<ApplicationExitInfo> ends(Context context) {
        ActivityManager manager = context.getSystemService(ActivityManager.class);
        try {
            return manager.getHistoricalProcessExitReasons(context.getPackageName(), 0, 5);
        } catch (RuntimeException e) {
            return java.util.Collections.emptyList();
        }
    }

    /** A share window for one text file with all of it. */
    static Intent shareIntent(Context context) {
        File file;
        try {
            file = write(context);
        } catch (IOException e) {
            Log.e(TAG, "no log to share", e);
            return null;
        }
        Uri uri = LogProvider.uriFor(context, file);
        Intent send = new Intent(Intent.ACTION_SEND);
        send.setType("text/plain");
        send.putExtra(Intent.EXTRA_STREAM, uri);
        send.putExtra(Intent.EXTRA_SUBJECT, "Bulk Slash log");
        send.setClipData(ClipData.newRawUri(file.getName(), uri));
        send.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION);
        Intent chooser = Intent.createChooser(send, "Share the game's log");
        chooser.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION);
        return chooser;
    }

    private static File write(Context context) throws IOException {
        File folder = LogProvider.folder(context), dir = context.getFilesDir();
        if (!folder.isDirectory() && !folder.mkdirs()) {
            throw new IOException("no " + folder);
        }
        File all = new File(folder, "BulkSlash-log.txt");
        try (OutputStream out = new FileOutputStream(all)) {
            say(out, head(context));
            for (ApplicationExitInfo end : ends(context)) {
                say(out, "\n===== ended " + time(end.getTimestamp()) + ", reason " + end.getReason() + ", status " + end.getStatus()
                        + (end.getDescription() == null ? "" : ": " + end.getDescription()) + " =====\n");
                if (crash(end)) {
                    trace(out, end);
                }
            }
            for (String name : FILES) {
                part(out, name, new File(dir, name));
            }
            for (String name : FILES) {
                part(out, "the run before: " + name, new File(dir, BEFORE + name));
            }
        }
        return all;
    }

    private static String head(Context context) {
        String version = "?";
        try {
            PackageInfo info = context.getPackageManager().getPackageInfo(context.getPackageName(), 0);
            version = info.versionName + " (" + info.getLongVersionCode() + ")";
        } catch (Exception e) {
            Log.w(TAG, "no version", e);
        }
        String text = "Bulk Slash " + version + "\nDevice: " + Build.MANUFACTURER + " " + Build.MODEL + " (" + Build.DEVICE + ")\n";
        if (Build.VERSION.SDK_INT >= 31) {
            text += "SoC: " + Build.SOC_MANUFACTURER + " " + Build.SOC_MODEL + "\n";
        }
        return text + "Android " + Build.VERSION.RELEASE + " (API " + Build.VERSION.SDK_INT + ")\nShared: "
                + time(System.currentTimeMillis()) + "\n";
    }

    /** Android's own report of a crash is not all text: the words in it are, with the names of the routines. */
    private static void trace(OutputStream out, ApplicationExitInfo end) {
        try (InputStream in = end.getTraceInputStream()) {
            if (in == null) {
                return;
            }
            StringBuilder word = new StringBuilder();
            int c, count = 0;
            while ((c = in.read()) >= 0 && count < 96 * 1024) {
                if (c >= 32 && c < 127) {
                    word.append((char) c);
                    continue;
                }
                if (word.length() >= 5) {
                    say(out, word + "\n");
                    count += word.length();
                }
                word.setLength(0);
            }
        } catch (IOException e) {
            Log.w(TAG, "no trace", e);
        }
    }

    private static void part(OutputStream out, String name, File file) throws IOException {
        if (!file.exists()) {
            return;
        }
        say(out, "\n===== " + name + " =====\n");
        try (FileInputStream in = new FileInputStream(file)) {
            byte[] some = new byte[65536];
            long skip = file.length() - MOST;
            int n;
            if (skip > 0) {
                //noinspection ResultOfMethodCallIgnored
                in.skip(skip);
            }
            while ((n = in.read(some)) > 0) {
                out.write(some, 0, n);
            }
        }
    }

    private static String time(long millis) {
        return new SimpleDateFormat("yyyy-MM-dd HH:mm:ss", Locale.ROOT).format(new Date(millis));
    }

    private static void say(OutputStream out, String text) throws IOException {
        out.write(text.getBytes(StandardCharsets.UTF_8));
    }
}
