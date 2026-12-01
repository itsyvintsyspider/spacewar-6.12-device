package com.nothing.onlineconfig;

import android.content.Context;

import org.json.JSONArray;

// No Nothing cloud config provider here, so there is never any config
public class ConfigGrabber {

    private final String mProjectName;

    public ConfigGrabber(Context context, String projectName) {
        mProjectName = projectName;
    }

    String getProjectName() {
        return mProjectName;
    }

    public JSONArray grabConfig() {
        return new JSONArray();
    }
}
