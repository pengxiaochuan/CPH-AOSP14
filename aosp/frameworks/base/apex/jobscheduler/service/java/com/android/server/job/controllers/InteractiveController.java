/* ******************************************************************************
 * Copyright Notice:
 * Copyright 2025-2025, Huawei Technologies Co., Ltd. ALL Rights Reserved.
 *
 * Warning: This computer software sourcecode is protected by copyright law
 * and international treaties. Unauthorized reproduction or distribution
 * of this sourcecode, or any portion of it, may result in severe civil and
 * criminal penalties, and will be prosecuted to the maximum extent
 * possible under the law.
 * *******************************************************************************context.getSystemService
 */
package com.android.server.job.controllers;

import static com.android.server.job.JobSchedulerService.sElapsedRealtimeClock;

import android.app.AlarmManager;
import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.IntentFilter;
import android.os.UserHandle;
import android.util.ArraySet;
import android.util.Log;
import android.util.Slog;
import android.util.proto.ProtoOutputStream;

import android.util.IndentingPrintWriter;
import com.android.server.job.JobSchedulerService;

import java.util.Random;
import java.util.function.Predicate;

public class InteractiveController extends StateController {
    private static final String TAG = "JobScheduler.InteractiveController";

    private static final boolean DEBUG = JobSchedulerService.DEBUG
            || Log.isLoggable(TAG, android.util.Log.DEBUG);

    final ArraySet<JobStatus> mTrackedTasks = new ArraySet<>();

    private InteractiveTracker mInteractiveTracker;

    private long mRemainNoInteractiveThreshold;

    public InteractiveController(JobSchedulerService service) {
        super(service);
        mInteractiveTracker = new InteractiveTracker();
    }

    @Override
    public void maybeStartTrackingJobLocked(JobStatus taskStatus, JobStatus lastJob) {
        if (taskStatus.hasNoInteractiveConstraint()) {
            final long nowElapsed = sElapsedRealtimeClock.millis();
            mTrackedTasks.add(taskStatus);
            taskStatus.setTrackingController(JobStatus.TRACKING_NO_INTERACTIVE);
            taskStatus.setNoInteractiveConstraintSatisfied(nowElapsed, mInteractiveTracker.isNoInteractive());
        }
    }

    @Override
    public void maybeStopTrackingJobLocked(JobStatus taskStatus, JobStatus incomingJob) {
        if (taskStatus.clearTrackingController(JobStatus.TRACKING_NO_INTERACTIVE)) {
            mTrackedTasks.remove(taskStatus);
        }
    }

    @Override
    public void dumpControllerStateLocked(IndentingPrintWriter pw, Predicate<JobStatus> predicate) {
        pw.println("Currently isNoInteractive: " + mInteractiveTracker.isNoInteractive());
        pw.println("No Interactive Threshold: " + mRemainNoInteractiveThreshold);

        for (int i = 0; i < mTrackedTasks.size(); i++) {
            final JobStatus js = mTrackedTasks.valueAt(i);
            if (!predicate.test(js)) {
                continue;
            }
            pw.print("#");
            js.printUniqueId(pw);
            pw.print(" from ");
            UserHandle.formatUid(pw, js.getSourceUid());
            pw.println();
        }
    }

    @Override
    public void dumpControllerStateLocked(ProtoOutputStream proto, long fieldId,
            Predicate<JobStatus> predicate) {
    }

    public void onInteraciveChange(boolean isInteractive) {
        mInteractiveTracker.onInteraciveChange(isInteractive);
    }

    private void reportNewIdleState(boolean isNoInteractive) {
        synchronized (mLock) {
            final long nowElapsed = sElapsedRealtimeClock.millis();
            for (int i = mTrackedTasks.size() - 1; i >= 0; i--) {
                mTrackedTasks.valueAt(i).setNoInteractiveConstraintSatisfied(nowElapsed, isNoInteractive);
            }
        }
        mStateChangedListener.onControllerStateChanged(null);
    }

    public final class InteractiveTracker {
        private AlarmManager mAlarm;
        private boolean mNoInteractive;
        private long mIdleWindowSlop;

        private AlarmManager.OnAlarmListener mScreenAlarmListener = () -> {
            handleNoInteractiveTrigger();
        };

        public InteractiveTracker() {
            mAlarm = (AlarmManager) mContext.getSystemService(Context.ALARM_SERVICE);
            mRemainNoInteractiveThreshold = mContext.getResources().getInteger(
                    com.android.internal.R.integer.config_jobSchedulerInactivityIdleThreshold) + (new Random().nextInt(121) * 60 * 1000);

            mIdleWindowSlop = mContext.getResources().getInteger(
                    com.android.internal.R.integer.config_jobSchedulerIdleWindowSlop);
        }

        public boolean isNoInteractive() {
            return mNoInteractive;
        }

        public void onInteraciveChange(boolean isInteractive) {
            if (isInteractive) {
                Slog.i(TAG, "Phone is in interactive mode");
                mAlarm.cancel(mScreenAlarmListener);
                if (mNoInteractive) {
                    mNoInteractive = false;
                    reportNewIdleState(mNoInteractive);
                }
            } else {
                Slog.i(TAG, "Phone is not in interactive mode, wait alarm to trigger");
                long nowElapsed = JobSchedulerService.sElapsedRealtimeClock.millis();
                long when = nowElapsed + mRemainNoInteractiveThreshold;
                mAlarm.setWindow(AlarmManager.ELAPSED_REALTIME_WAKEUP, when, mIdleWindowSlop, "JobScheduler InteractiveController", mScreenAlarmListener, null);
            }
        }

        private void handleNoInteractiveTrigger() {
            if (!mNoInteractive) {
                Slog.i(TAG, "Phone is not in interactive mode for a period of time, report job control state");
                mNoInteractive = true;
                reportNewIdleState(mNoInteractive);
            }
        }
    }
}
