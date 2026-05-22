package com.nullzone.game;

import android.app.Activity;
import android.content.Context;
import android.content.res.AssetFileDescriptor;
import android.media.AudioAttributes;
import android.media.AudioFocusRequest;
import android.media.AudioManager;
import android.media.SoundPool;
import android.os.Build;
import android.util.Log;

import java.io.IOException;
import java.util.HashMap;
import java.util.HashSet;
import java.util.Map;
import java.util.Set;

public final class AndroidAudio {
    private static final String TAG = "NullZoneAudio";
    private static SoundPool soundPool;
    private static Context context;
    private static final Set<Integer> loadedSounds = new HashSet<>();
    private static final Map<Integer, PendingPlay> pendingPlays = new HashMap<>();

    private static final class PendingPlay {
        final float volume;
        final float pitch;

        PendingPlay(float volume, float pitch) {
            this.volume = volume;
            this.pitch = pitch;
        }
    }

    private AndroidAudio() {
    }

    public static synchronized void init(Activity activity) {
        if (soundPool != null) return;

        context = activity.getApplicationContext();
        activity.setVolumeControlStream(AudioManager.STREAM_MUSIC);

        AudioManager audioManager = (AudioManager) context.getSystemService(Context.AUDIO_SERVICE);
        if (audioManager != null) {
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
                AudioAttributes focusAttributes = new AudioAttributes.Builder()
                        .setUsage(AudioAttributes.USAGE_GAME)
                        .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION)
                        .build();
                AudioFocusRequest request = new AudioFocusRequest.Builder(AudioManager.AUDIOFOCUS_GAIN)
                        .setAudioAttributes(focusAttributes)
                        .build();
                audioManager.requestAudioFocus(request);
            } else {
                audioManager.requestAudioFocus(null, AudioManager.STREAM_MUSIC, AudioManager.AUDIOFOCUS_GAIN);
            }
        }

        AudioAttributes attributes = new AudioAttributes.Builder()
                .setUsage(AudioAttributes.USAGE_GAME)
                .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION)
                .build();

        soundPool = new SoundPool.Builder()
                .setAudioAttributes(attributes)
                .setMaxStreams(16)
                .build();

        soundPool.setOnLoadCompleteListener((pool, sampleId, status) -> {
            if (status == 0) {
                synchronized (AndroidAudio.class) {
                    loadedSounds.add(sampleId);
                    PendingPlay pending = pendingPlays.remove(sampleId);
                    if (pending != null) playLoaded(sampleId, pending.volume, pending.pitch);
                }
                Log.i(TAG, "Loaded sound " + sampleId);
            } else {
                Log.w(TAG, "Failed loading sound " + sampleId + " status=" + status);
            }
        });

        Log.i(TAG, "SoundPool initialized");
    }

    public static synchronized int load(String assetPath) {
        if (soundPool == null || context == null) {
            Log.w(TAG, "load before init: " + assetPath);
            return 0;
        }

        try (AssetFileDescriptor afd = context.getAssets().openFd(assetPath)) {
            int soundId = soundPool.load(afd, 1);
            Log.i(TAG, "Requested load " + assetPath + " -> " + soundId);
            return soundId;
        } catch (IOException ex) {
            Log.e(TAG, "Could not load " + assetPath, ex);
            return 0;
        }
    }

    public static synchronized void play(int soundId, float volume, float pitch) {
        if (soundPool == null) {
            Log.w(TAG, "play before init");
            return;
        }
        if (soundId == 0) {
            Log.w(TAG, "play invalid id 0");
            return;
        }
        if (!loadedSounds.contains(soundId)) {
            pendingPlays.put(soundId, new PendingPlay(volume, pitch));
            Log.w(TAG, "queued play before loaded id=" + soundId);
            return;
        }

        playLoaded(soundId, volume, pitch);
    }

    private static void playLoaded(int soundId, float volume, float pitch) {
        float clampedVolume = Math.max(0.0f, Math.min(volume, 1.0f));
        float clampedPitch = Math.max(0.5f, Math.min(pitch, 2.0f));
        int streamId = soundPool.play(soundId, clampedVolume, clampedVolume, 1, 0, clampedPitch);
        Log.i(TAG, "Play sound id=" + soundId + " stream=" + streamId + " vol=" + clampedVolume + " pitch=" + clampedPitch);
    }

    public static synchronized void release() {
        if (soundPool != null) {
            soundPool.release();
            soundPool = null;
            loadedSounds.clear();
            pendingPlays.clear();
            Log.i(TAG, "SoundPool released");
        }
    }
}
