package com.nothing.onlineconfig;

import android.content.Context;
import android.database.ContentObserver;
import android.os.Handler;

public class ConfigObserver extends ContentObserver {

    public interface ConfigUpdater {
        void updateConfig(org.json.JSONArray config);
    }

    private final ConfigGrabber mConfigGrabber;
    private final ConfigUpdater mConfigUpdater;
    private final Context mContext;

    public ConfigObserver(Context context, Handler handler, ConfigUpdater updater, String projectName) {
        super(handler);
        mContext = context;
        mConfigUpdater = updater;
        mConfigGrabber = new ConfigGrabber(context, projectName);
    }

    @Override
    public void onChange(boolean selfChange) {
        mConfigUpdater.updateConfig(mConfigGrabber.grabConfig());
    }

    public void register() {
        // Nothing to observe
    }

    public void unregister() {
        mContext.getContentResolver().unregisterContentObserver(this);
    }
}
