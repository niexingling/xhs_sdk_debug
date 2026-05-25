//
// Created by 1 on 2026/2/13.
//

#ifndef XIAOHONGSHUDLL_LIBRARY_H
#define XIAOHONGSHUDLL_LIBRARY_H

#include <string>

#if defined(_MSC_VER) || defined(WIN64) || defined(_WIN64) || defined(__WIN64__) || defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(__NT__)
    #ifdef XIAOHONGSHUDLL_LIBRARY
        #define XHS_API __declspec(dllexport)
    #else
        #define XHS_API __declspec(dllimport)
    #endif
#else
    #define XHS_API
#endif
class XhsLoginClient;
class XhsSearchClient;
class XhsNoteDetailClient;
class XhsActionClient;
class XhsUploadClient;
class XhsPublishClient;
class XhsCreatorClient;
class XhsCommentClient;
class XhsCasClient;
#include "LicenseManager/LicenseManager.h"
struct ActionResult {
    bool success;
    std::string msg;
    std::string raw_response;
    std::string data;
};
//定义C风格的AtUser结构体 方便跨语言传递 对象数组
struct XhsAtUser {
    const char* user_id;
    const char* nickname;
};
extern  "C"{
    /**
     * @brief  全局初始化引擎
     * 用于预热 HttpClient,ssl库 和 QUICKJS环境
     */
    XHS_API void Xhs_InitEngine();

    // ================== 登录模块 ==================
    /**
     * @brief 创建XhsLoginClient实例
     * @return 返回对象指针
     */
    XHS_API XhsLoginClient* Xhs_CreateLoginClient();
    /**
     * @brief 销魂XhsLoginClient实例
     * @param client要销毁的 对象指针
     */
    XHS_API void Xhs_DestroyLoginClient(XhsLoginClient* client);
    //导出设置 cookie的 接口
    XHS_API void Xhs_SetGlobalCookie(const char* cookie);

    // ================== 搜索模块 ==================
    /**
     * @brief 创建 XhsSearchClient实例
     */
    XHS_API XhsSearchClient* Xhs_CreateSearchClient();
    /**
     * 销毁 XhsSearchClient实例
     */
    XHS_API void Xhs_DestroySearchClient(XhsSearchClient* client);

    /**
     * @brief 创建 XhsNoteDetailClient实例
     */
    XHS_API XhsNoteDetailClient* Xhs_CreateNoteDetailClient();
    /**
     * @brief 销毁 XhsNoteDetailClient实例
     */
    XHS_API void Xhs_DestroyNoteDetailClient(XhsNoteDetailClient* client);
    /**
     * @brief 创建XhsActionClient实例
     */
    XHS_API XhsActionClient* Xhs_CreateActionClient();
    /**
     * @brief 销毁 XhsActionClient 实例
     */
    XHS_API void Xhs_DestroyActionClient(XhsActionClient* client);
    /**
     * @brief 对笔记点赞
     * @param client 客户端实例
     * @param note_oid 笔记ID
     * @return ActionResult 结构体
     */
    XHS_API ActionResult Xhs_LikeNote(XhsActionClient* client, const char* note_oid);
    // 取消点赞
    XHS_API ActionResult Xhs_DislikeNote(XhsActionClient* client, const char* note_oid);
    //收藏笔记
    XHS_API ActionResult Xhs_CollectNote(XhsActionClient* client, const char* note_id);
    //取消收藏
    XHS_API ActionResult Xhs_UncollectNote(XhsActionClient* client, const char* note_id);
    //关注用户
    XHS_API ActionResult Xhs_FollowUser(XhsActionClient* client, const char* target_user_id);
    //实现取消关注
    XHS_API ActionResult Xhs_UnfollowUser(XhsActionClient* client, const char* target_user_id);
    //创建 XhsCommentClient实例
    XHS_API XhsCommentClient* Xhs_CreateCommentClient();
    //销毁 XhsCommentClient实例
    XHS_API void Xhs_DestroyCommentClient(XhsCommentClient* client);
    /**
     * @brief 发布评论/回复评论
     * @param client 评论客户端实例
     * @param note_id 目标笔记 ID
     * @param content 评论文本
     * @param target_comment_id 回复目标评论的 ID (直接评论笔记传 nullptr 或 "")
     * @param at_users 需要艾特的用户数组指针 (不艾特传 nullptr)
     * @param at_users_count 艾特用户的数量 (不艾特传 0)
     */
    XHS_API ActionResult Xhs_PostComment(XhsCommentClient* client,const char* note_id,const char* content,const char* target_comment_id,const XhsAtUser* at_users,int at_users_count);
    /**
     * @brief 删除评论
     * @param client 评论客户端实例
     * @param note_id 笔记的ID
     * @param comment_id 要删除的评论ID
     * @return ActionResult 成功状态和服务器响应
     */
    XHS_API ActionResult Xhs_DeleteComment(XhsCommentClient* client, const char* note_id, const char* comment_id);
    /**
     * @brief 给评论点赞
     * @param client 评论客户端实例
     * @param note_id 笔记的ID
     * @param comment_id 要点赞的评论ID
     * @return ActionResult 成功状态和服务器响应
     */
    XHS_API ActionResult Xhs_LikeComment(XhsCommentClient* client, const char* note_id, const char* comment_id);
    /**
     * @brief 取消评论点赞
     * @param client 评论客户端实例
     * @param note_id 笔记的ID
     * @param comment_id 要点赞的评论ID
     * @return ActionResult 成功状态和服务器响应
     */
    XHS_API ActionResult Xhs_DislikeComment(XhsCommentClient* client, const char* note_id, const char* comment_id);
    //创建XhsUploadClient实例
    XHS_API XhsUploadClient* Xhs_CreateUploadClient();
    //销毁XhsUploadClient实例
    XHS_API void Xhs_DestroyUploadClient(XhsUploadClient* client);
    /**
     * @brief上传本地视频到云端
     * @param client 客户端实例
     * @param file_path 本地视频文件的绝对路径
     * @return ActionResult 成功时 success = true 且 raw_response 中存放视频的 file_id
     */
    XHS_API ActionResult Xhs_UploadVideo(XhsUploadClient* client, const char* video_path);
    /**
     * @brief 上传本地图片到云端作为 封面
     * @param client 客户端实例
     * @param image_path 本地图片文件的绝对路径
     * @return ActionResult 成功时 success = true 且 raw_response中存放图片的 file_id
     */
    XHS_API ActionResult Xhs_UploadImage(XhsUploadClient* client,const char* image_path);
    //创建 XhsPublishClient 实例
    XHS_API XhsPublishClient* Xhs_CreatePublishClient();
    //销毁 XhsPublishClient 实例
    XHS_API void Xhs_DestroyPublishClient(XhsPublishClient* client);
    /**
     * @brief 发布视频笔记
     * @param client PublishClient实例
     * @param title 标题
     * @param desc 正文 (支持 "#话题[话题]#" 格式)
     * @param video_id 视频云端ID
     * @param cover_id 封面图片云端ID
     * @param is_original 是否原创
     * @return ActionResult 成功时 raw_response 为发布成功的笔记ID
     */
    XHS_API ActionResult Xhs_PublishVideoNote(XhsPublishClient* client,
                                              const char* title,
                                              const char* desc,
                                              const char* video_id,
                                              const char* cover_id,
                                              bool is_original);
    /**
     * @brief 发布图文笔记
     * @param client PublishClient实例
     * @param title 标题
     * @param desc 正文
     * @param image_ids_comma_separated 多张图片的云端ID，用逗号分隔 (例: "id1,id2")
     * @param is_original 是否原创
     * @param allow_coproduce 是否允许合拍
     * @param allow_copy 是否允许复制
     * @return ActionResult
     */
    XHS_API ActionResult Xhs_PublishImageNote(XhsPublishClient* client,
                                              const char* title,
                                              const char* desc,
                                              const char* image_ids_comma_separated,
                                              bool is_original,
                                              bool allow_coproduce,
                                              bool allow_copy);
    /**
     * @brief 创建 XhsCreatorClient 实例
     */
    XHS_API XhsCreatorClient* Xhs_CreateCreatorClient();

    /**
     * @brief 销毁 XhsCreatorClient 实例
     */
    XHS_API void Xhs_DestroyCreatorClient(XhsCreatorClient* client);
    /**
     * @brief 获取创作者个人信息 (兼具验活Cookie功能)
     * @param client 客户端实例
     * @return ActionResult 成功时 raw_response 中存放 JSON 格式的个人信息
     */
    XHS_API ActionResult Xhs_GetCreatorInfo(XhsCreatorClient* client);
    /**
     *@brief 创建XhsCasClient实例 无需卡密验证
     */
    XHS_API XhsCasClient* Xhs_CreateCasClient();
    /**
     * @broef 销毁 XhsCasClient实例
     */
    XHS_API void Xhs_DestroyCasClient(XhsCasClient* client);
    /**
     * @brief 获取专业号登录二维码
     * @param client 客户端实例
     * @return ActionResult 成功 时候 raw_response 包含二维码相关 JSON
     */
    XHS_API ActionResult Xhs_GetCasQrCode(XhsCasClient* client);
    /**
     * @brief 检查专业号二维码状态
     */
    XHS_API ActionResult Xhs_CheckCasQrCodeStatus(XhsCasClient* client, const char* qr_id);
    /**
     * @brief 发送专业号私信/客服消息
     */
    XHS_API ActionResult Xhs_CasSendMessage(XhsCasClient* client,
                                            const char* sender_porch_id,
                                            const char* receiver_id,
                                            const char* content,
                                            const char* c_user_id,
                                            const char* auth_token);
    /**
     * @brief [一键引流] 发送微信复制名片卡片
     * @param client 客户端实例
     * @param sender_porch_id 发送者(自身)的用户ID
     * @param receiver_id 接收者的用户ID
     * @param wechat_id 你要让用户复制的微信号 (如 "mywechat123")
     * @param wechat_name 卡片上显示的名字 (如 "小红书顾问-神风")
     * @param avatar_url 卡片上显示的头像图片地址
     * @param c_user_id 客服账户ID (canary_user_id)
     * @param auth_token AT-xxx 授权凭证
     */
    /**
     * @brief [一键引流] 发送微信复制名片卡片
     * @param client 客户端实例
     * @param sender_porch_id 发送者(自身)的用户ID
     * @param receiver_id 接收者的用户ID
     * @param card_id 真实的卡片ID (从聚光后台获取)
     * @param wechat_id 你要让用户复制的微信号
     * @param wechat_name 卡片上显示的名字
     * @param avatar_url 卡片上显示的头像图片地址 (传 nullptr 则使用默认)
     * @param c_user_id 客服账户ID (canary_user_id)
     * @param auth_token AT-xxx 授权凭证
     */
    XHS_API ActionResult Xhs_CasSendWechatCard(XhsCasClient* client,
                                               const char* sender_porch_id,
                                               const char* receiver_id,
                                               const char* card_id,
                                               const char* wechat_id,
                                               const char* wechat_name,
                                               const char* avatar_url,
                                               const char* c_user_id,
                                               const char* auth_token);
    /**
     * @brief 使用 ST 换取 Access Token (AT)
     * @param ticket 扫码成功返回的 ST-xxx 票据
     * @return ActionResult 成功时 data 字段存放 AT-xxx 字符串
     */
    XHS_API ActionResult Xhs_ExchangeTicketForToken(XhsCasClient* client, const char* ticket);
    /**
     * @brief 获取聚光平台登录二维码
     */
    XHS_API ActionResult Xhs_GetJuguangQrCode(XhsCasClient* client);

    /**
     * @brief 检查聚光平台二维码状态
     */
    XHS_API ActionResult Xhs_CheckJuguangQrCodeStatus(XhsCasClient* client, const char* qr_id);
    //激活授权 返回true表示 激活成功
    XHS_API bool Xhs_Activate(const char* key);
    //获取 过期 时间
    XHS_API const char* Xhs_GetExpireDate();
}
#endif //XIAOHONGSHUDLL_LIBRARY_H