package com.android.server;

import static com.android.mediasoup.lib.RoomClient.MSG_RTC_DISDISTROY;

import android.content.Context;
import android.os.IBinder;
import android.os.RemoteException;
import android.os.pushserver.IRTCPushServer;
import android.util.Log;
import android.util.Slog;

import com.android.mediasoup.lib.IRoomClientCallback;
import com.android.mediasoup.lib.RoomClient;
import com.android.server.audio.AudioService;
import com.android.server.display.DisplayManagerService;
import com.android.server.input.InputManagerService;
import com.android.server.wm.WindowManagerService;

import java.util.HashMap;

public class RTCPushService extends IRTCPushServer.Stub {
    private static final String TAG = "RTCPushServcie";
    private Context mContext;
    private WindowManagerService mWindowsManagerService;
    private AudioService mAudioService;
    private InputManagerService mInputManagerService;

    private String mSignalurl, mSignalToken;
    private RoomClient mRoomClient;
    private HashMap<String, RoomClient> rooms = new HashMap<>();
    private String mRoomId , mPeerId;

    public RTCPushService(Context context, WindowManagerService winManagerService, AudioService audioService, InputManagerService inputManagerService) {
        mContext = context;
        mWindowsManagerService = winManagerService;
        mAudioService = audioService;
        mInputManagerService = inputManagerService;
        Slog.e("RTCPushService", "init Service with displayManagerService11");
        //jionRoom("12348765", "12312312");
        //Logger.setLogLevel(Logger.LogLevel.LOG_DEBUG);
        //Logger.setDefaultHandler();
        //MediasoupClient.initialize(mContext);
    }

    @Override
    public void setPushParams(String roomId, String uId, String signalurl) throws RemoteException {
        Slog.e("RTCPushService", "setPushParams with params: signalurl: "+signalurl + " uID:" + uId);
        jionRoom(roomId, uId, signalurl);
    }

    @Override
    public boolean isInPublish(String mPeerId) throws RemoteException {
        return mRoomClient != null && rooms.containsKey(mPeerId);
    }

    @Override
    public void leaveRoom(String mPeerId) throws RemoteException {
        if(rooms.containsKey(mPeerId)){
            mPeerId = null;
            rooms.get(mPeerId).free();
            rooms.remove(mPeerId);
        }
    }

    public void jionRoom(String roomId, String peerId, String signalurl){
        if(rooms.containsKey(peerId)){
            Log.e("LTZ", "Session:"+ peerId+" has published");
            return;
        }
        mRoomId = roomId;
        mPeerId = peerId;
        mSignalurl = signalurl;
        initRoomClient();
        rooms.put(peerId, mRoomClient);
        jionRoom();

        if(rooms.size() > 10){
            try{
                String needremovekey = rooms.keySet().iterator().next();
                rooms.get(needremovekey).free();
                rooms.get(needremovekey).distroy();
                rooms.remove(needremovekey);
                Log.e("LTZ", "连接数超过10个，触发释放连接资源:"+needremovekey);
            }catch (Exception e){}
        }
    }

    private void initRoomClient() {
        mRoomClient =
                new RoomClient(
                        mContext, mInputManagerService, mSignalurl, mWindowsManagerService, mPeerId, new IRoomClientCallback() {
                    @Override
                    public void onRoomClientCallback(int msg, Object data) {
                        if(msg == MSG_RTC_DISDISTROY){
                            try{
                                rooms.get(data.toString()).distroy();
                                rooms.remove(data.toString());
                                Log.e("LTZ", "信令主动触发断连，释放连接资源:"+data);
                            }catch (Exception e){}
                        }
                    }
                });
    }

    //加入房间
    private void jionRoom() {
        mRoomClient.joinRoom();
    }

    @Override
    public IBinder asBinder() {
        return super.asBinder();
    }
}
