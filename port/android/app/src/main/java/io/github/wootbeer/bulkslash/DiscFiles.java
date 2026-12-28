package io.github.wootbeer.bulkslash;

import android.app.Activity;
import android.app.AlertDialog;
import android.content.res.AssetFileDescriptor;
import android.database.Cursor;
import android.net.Uri;
import android.provider.OpenableColumns;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.Locale;

/**
 * Copies the image of the disc into the app's storage: Android gives an address for each file that was chosen, and a .cue
 * could not find its .bin files. Runs on the game's thread, with a window that shows how far it is.
 */
final class DiscFiles {
    private DiscFiles() {
    }

    /** The path of the image: the .cue if there is one, else the .chd, .iso or .bin. */
    static String copy(Activity activity, String[] addresses) throws IOException {
        File next = new File(activity.getFilesDir(), "disc.new"), disc = new File(activity.getFilesDir(), "disc");
        String[] names = new String[addresses.length];
        long all = 0, done = 0;
        String image = null;

        for (int i = 0; i < addresses.length; i++) {
            names[i] = name(activity, Uri.parse(addresses[i]));
            all += Math.max(size(activity, Uri.parse(addresses[i])), 0);
        }
        for (String kind : new String[] { ".cue", ".chd", ".iso", ".bin" }) {
            for (String n : names) {
                if (image == null && n.toLowerCase(Locale.ROOT).endsWith(kind)) {
                    image = n;
                }
            }
        }
        if (image == null) {
            throw new IOException("Please choose a .chd, .cue, .iso or .bin");
        }
        if (image.toLowerCase(Locale.ROOT).endsWith(".cue") && names.length < 2) {
            throw new IOException("Please choose the .cue together with all of its .bin files (press long to choose several)");
        }
        delete(next);
        if (!next.mkdirs()) {
            throw new IOException("Nothing can be written in the app's storage");
        }
        if (all > 0 && next.getUsableSpace() < all + (64L << 20)) {
            delete(next);
            throw new IOException("Not enough free space: the disc needs " + (all >> 20) + " MB" + (disc.exists() ? ", beside the one that is there" : ""));
        }
        AlertDialog[] window = new AlertDialog[1];
        activity.runOnUiThread(() -> window[0] = new AlertDialog.Builder(activity, android.R.style.Theme_DeviceDefault_Dialog_Alert)
                .setTitle("Copying the disc").setMessage("0%").setCancelable(false).show());
        try {
            byte[] part = new byte[1 << 20];
            int told = 0;
            for (int i = 0; i < addresses.length; i++) {
                try (InputStream in = activity.getContentResolver().openInputStream(Uri.parse(addresses[i]));
                     OutputStream out = new FileOutputStream(new File(next, names[i]))) {
                    if (in == null) {
                        throw new IOException(names[i] + " can't be read");
                    }
                    int n;
                    while ((n = in.read(part)) > 0) {
                        out.write(part, 0, n);
                        done += n;
                        int percent = all > 0 ? (int) Math.min(done * 100 / all, 100) : 0;
                        if (percent != told) {
                            told = percent;
                            activity.runOnUiThread(() -> {
                                if (window[0] != null) {
                                    window[0].setMessage(percent + "%");
                                }
                            });
                        }
                    }
                }
            }
            delete(disc);
            if (!next.renameTo(disc)) {
                throw new IOException("The files can't be moved to their place");
            }
        } catch (IOException | RuntimeException e) {
            delete(next);
            throw e instanceof IOException ? (IOException) e : new IOException(e.toString());
        } finally {
            activity.runOnUiThread(() -> {
                if (window[0] != null) {
                    window[0].dismiss();
                }
            });
        }
        return new File(disc, image).getPath();
    }

    private static String name(Activity activity, Uri uri) {
        String name = null;
        try (Cursor c = activity.getContentResolver().query(uri, new String[] { OpenableColumns.DISPLAY_NAME }, null, null, null)) {
            if (c != null && c.moveToFirst()) {
                name = c.getString(0);
            }
        } catch (RuntimeException e) {
            // it has none: the address has one, as a rule
        }
        if (name == null) {
            name = uri.getLastPathSegment() == null ? "disc" : uri.getLastPathSegment();
        }
        name = name.substring(Math.max(name.lastIndexOf('/'), name.lastIndexOf('\\')) + 1);
        return name.isEmpty() || name.startsWith(".") ? "disc" + name : name;
    }

    private static long size(Activity activity, Uri uri) {
        try (AssetFileDescriptor f = activity.getContentResolver().openAssetFileDescriptor(uri, "r")) {
            return f == null ? 0 : f.getLength();
        } catch (IOException | RuntimeException e) {
            return 0;
        }
    }

    private static void delete(File f) {
        File[] in = f.listFiles();
        if (in != null) {
            for (File k : in) {
                delete(k);
            }
        }
        //noinspection ResultOfMethodCallIgnored
        f.delete();
    }
}
