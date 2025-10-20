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
import com.android.server.input.InputManagerService;
import com.android.server.wm.FocusChangeListener;
import com.android.server.wm.WindowManagerService;

import java.util.HashMap;
import java.util.LinkedList;
import java.util.List;

public class RTCPushService extends IRTCPushServer.Stub implements FocusChangeListener {
    private static final String TAG = "RTCPushServcie";
    private Context mContext;
    private WindowManagerService mWindowsManagerService;
    private AudioService mAudioService;
    private InputManagerService mInputManagerService;

    private String mSignalurl, mSignalToken;
    private RoomClient mRoomClient;
    private HashMap<String, RoomClient> rooms = new HashMap<>();
    private List<String> roomlist = new LinkedList<>();//房间列表
    private String mRoomId , mPeerId;

    public RTCPushService(Context context, WindowManagerService winManagerService, AudioService audioService, InputManagerService inputManagerService) {
        mContext = context;
        mWindowsManagerService = winManagerService;
        mAudioService = audioService;
        mInputManagerService = inputManagerService;
        registerFocusChangeListener();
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
            rooms.get(mPeerId).distroy();
            rooms.remove(mPeerId);
            roomlist.remove(mPeerId);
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
        roomlist.add(peerId);
        jionRoom();

        if(roomlist.size() > 6){
            try{
                String needremovekey = roomlist.remove(0);
                rooms.get(needremovekey).distroy();
                rooms.remove(needremovekey);
                Log.e("LTZ", "连接数超过6个，触发释放连接资源:"+needremovekey);
            }catch (Exception e){
                e.printStackTrace();
            }
        }
    }

    //输入法焦点变更考虑埋点位置：base\services\core\java\com\android\server\inputmethod\InputMethodManagerService.java onShowHideSoftInputRequested
    //输入法焦点变更埋点位置：WindowManagerInternal onToggleImeRequested
    private void registerFocusChangeListener() {
        mWindowsManagerService.setForcusChangeListener(this);
    }

    @Override
    public void onFocusChangeListener(boolean isShow)//表示软键盘是否弹起，弹起表示有输入框获取到了焦点
    {
        if(roomlist == null || roomlist.size() == 0){
            return;
        }
        roomlist.forEach(
                room ->
            {
                try{
                    //rooms.get(room).sendFocuseChangeEvent(isShow?1:0);
                }catch (Exception e){}
            }
        );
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
                                roomlist.remove(data.toString());
                                Log.e("LTZ", "信令主动触发断连，释放连接资源:"+data);
                            }catch (Exception e){
                                e.printStackTrace();
                                Log.e("LTZ", "信令主动触发断连，释放连接资源: 但是由于对象不存在了 "+data);
                            }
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
