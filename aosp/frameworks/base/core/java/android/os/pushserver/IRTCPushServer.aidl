// IRTCPushServer.aidl
package android.os.pushserver;

// Declare any non-default types here with import statements
/**
  * @hide
  */
interface IRTCPushServer {
    /**
    * @hide
    */
    void setPushParams(@nullable String roomId,@nullable String uId,@nullable String signalurl);//设置推流服务的RoomId 及 用户ID
    /**
    * @hide
    */
    boolean isInPublish(@nullable String roomId);//给定是否在推流，可以传递指定房间ID，默认为空，则判断所有房间
    /**
    * @hide
    */
    void leaveRoom(@nullable String roomId); //离开房间，并停止推流
}