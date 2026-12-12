
// add the logic for recordign here.

/*
The idea is to record video when the object moves. 
Video recording will happen in a separate thread and does not block the main thread.
Main thread only insert frames into a buffer when motion is detected.

This is the dequence of events that need to happen: 
1. Record 2 sec video in a buffer to preprend to the moving frames when motion is detected.
2. move the detected frames into a buffer as long as the object is moving.
3. use a minimum threashold to detect object movement and stopping.
4. After object is stopped, still record for a short duration like 1 sec to record the stopping too.
5. check the feasibility of resumming the recording if the object moves again withing the stop window
*/

/*
1. Define a video buffer that will be used by the video writer to write the frames to the disk.

*/

