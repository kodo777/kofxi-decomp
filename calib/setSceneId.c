extern unsigned short g_sceneId;
extern unsigned short g_prevSceneId;
extern unsigned char g_9bd9d0;

/* statement order is the one that makes the scheduler emit the original store order */
void setSceneId(unsigned short id)
{
    g_prevSceneId = g_sceneId;
    g_sceneId = id;
    g_9bd9d0 = 0;
}
