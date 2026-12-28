package io.github.wootbeer.bulkslash;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.os.Process;

import java.io.File;

/** In a process of its own: waits until the game's has ended, and starts the game again. */
public class AgainActivity extends Activity {
    static final String AFTER = "after";
    private static final int EVERY = 100, LONGEST = 4000;      // milliseconds
    private final Handler handler = new Handler(Looper.getMainLooper());
    private int waited;

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        handler.post(this::look);
    }

    private void look() {
        int game = getIntent().getIntExtra(AFTER, 0);
        if (game > 0 && game != Process.myPid() && new File("/proc/" + game).exists()) {
            waited += EVERY;
            if (waited >= LONGEST) {
                Process.killProcess(game);      // it has saved everything before it asked for this
            }
            if (waited < LONGEST + 1000) {
                handler.postDelayed(this::look, EVERY);
                return;
            }
        }
        startActivity(new Intent(this, GameActivity.class).setAction(Intent.ACTION_MAIN)
                .addCategory(Intent.CATEGORY_LAUNCHER).addFlags(Intent.FLAG_ACTIVITY_NEW_TASK));
        finish();
    }

    @Override
    protected void onDestroy() {
        handler.removeCallbacksAndMessages(null);
        super.onDestroy();
    }
}
