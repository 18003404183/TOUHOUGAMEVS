#include "Danmaku.h"
#include "Config.h"
#include <algorithm>
#include <cmath>
#include "math.h"

std::vector<DanmakuPrefab> DanmakuPool::prefabs_;
std::vector<TrajectoryTemplate> DanmakuPool::trajectories_;

DanmakuPool::DanmakuPool(size_t pool_size) {
    // 一次性分配连续物理内存，杜绝 new/delete
    this->count = 0;
    pool_.resize(pool_size);
    for (auto& d : pool_) {
        d.active = false;
    }
}

uint16_t DanmakuPool::register_prefab(const DanmakuPrefab& prefab) {
    prefabs_.push_back(prefab);
    return static_cast<uint16_t>(prefabs_.size() - 1);
}

uint16_t DanmakuPool::register_trajectory(const TrajectoryTemplate& traj) {
    trajectories_.push_back(traj);
    return static_cast<uint16_t>(trajectories_.size() - 1);
}

void DanmakuPool::spawn(uint16_t prefab_id, glm::vec2 start_pos, float initial_speed, float initial_angle) {
    if (prefab_id >= prefabs_.size()) return;

    for (auto& d : pool_) {
        if (!d.active) {

            this->count++;
            d.active = true;
            d.prefab_id = prefab_id;
            d.pos = start_pos;
            d.current_speed = initial_speed;
            d.current_angle = initial_angle;
            
            // 绑定轨迹模板并重置状态机
            d.trajectory_id = prefabs_[prefab_id].default_traj_id;
            d.current_cmd_index = 0;
            d.cmd_timer = 0.0f;
            
            // 初始化向量
            d.vel.x = std::cos(d.current_angle) * d.current_speed;
            d.vel.y = std::sin(d.current_angle) * d.current_speed;
            return; 
        }
    }
}

void DanmakuPool::update(float delta) {
    std::cout << this->count << "\n";
    for (auto& d : pool_) {
        if (!d.active) continue;

        // 1. 指令流状态机解析
        if (d.trajectory_id < trajectories_.size()) {
            const auto& traj = trajectories_[d.trajectory_id];
            
            if (d.current_cmd_index < traj.commands.size()) {
                const auto& cmd = traj.commands[d.current_cmd_index];
                
                switch (cmd.type) {
                    case DanmakuCmdType::WAIT:
                        d.cmd_timer += delta;
                        if (d.cmd_timer >= cmd.param1) {
                            d.current_cmd_index++; // 时间到，执行下一条
                            d.cmd_timer = 0.0f;
                        }
                        break;
                    case DanmakuCmdType::SET_SPEED:
                        d.current_speed = cmd.param1;
                        d.current_cmd_index++;
                        break;
                    case DanmakuCmdType::TURN_ANGLE:
                        d.current_angle += cmd.param1 * (3.14159f / 180.0f); // 角度转弧度
                        d.current_cmd_index++;
                        break;
                    case DanmakuCmdType::ACCELERATE:
                        d.current_speed += cmd.param1 * delta;
                        d.cmd_timer += delta;
                        if (d.cmd_timer >= cmd.param2) { // param2 设为加速持续时间
                            d.current_cmd_index++;
                            d.cmd_timer = 0.0f;
                        }
                        break;
                    case DanmakuCmdType::SMOOTH_TURN:

                        // param1 = 需要转动的总角度 (例如 90 度，记得转成弧度)
                        // param2 = 转向耗费的总时间 (例如 1.0 秒)
                        
                        // 计算当前的角速度 (单位：弧度/秒)
                        float angular_speed = (cmd.param1 * (3.14159265f / 180.0f)) / cmd.param2;
                        
                        // 推进角度
                        //2026.10.13为了解决有一些角度偏差的问题引入 因为浮点误差 最后转的角度会略大于360度\
                        // 最后一次的deltatime多于360度所需的time(param2)所以最后一次的时间应该取cmd.param2 - d.cmd_timer
                        float turn_delta = std::min(delta, cmd.param2 - d.cmd_timer);
                        d.current_angle += angular_speed * turn_delta;
                        
                        // 累加时间
                        d.cmd_timer += delta;
                        
                        // 检查这个动作是否做完了
                        if (d.cmd_timer >= cmd.param2) {
                            // 动作完成！进入下一条指令
                            d.current_cmd_index++;
                            d.cmd_timer = 0.0f;
                            

                        }
                        break;

                }
            }
        }

        // 2. 物理运动推演
        d.vel.x = std::cos(d.current_angle) * d.current_speed;
        d.vel.y = std::sin(d.current_angle) * d.current_speed;
        d.pos += d.vel * delta;

        if (d.pos.x < 0-100 || d.pos.x > MAIN_WINDOW_WIDTH+100 || d.pos.y < 0-100 || d.pos.y > MAIN_WINDOW_HEIGHT+100) {
            this->count--;
            d.active = false;
        }
    }
}

void DanmakuPool::render(SDLRender& renderer) {
    auto res_mgr = ResourcesManager::get_instance();

    for (const auto& d : pool_) {
        if (!d.active) continue;

        const auto& prefab = prefabs_[d.prefab_id];
        Texture* tex = res_mgr->get_danmaku_texture(prefab.texture_id);

        // 如果需要子弹朝向运动方向，可以直接传入 d.current_angle (转换成角度)
        double render_angle = d.current_angle * (180.0 / 3.1415926535);

        renderer.draw_texture(
            tex, 
            d.pos, 
            prefab.base_scale, 
            prefab.base_size, 
            render_angle, 
            255 // alpha 默认不透明，后续可加到 d 中
        );
    }
}

void DanmakuPool::clear_pool()
{
    for(auto& a : this->pool_){
        if(!a.active) continue;
        this->count--;
        a.active = false;
    }
}

std::vector<DanmakuData> &DanmakuPool::get_raw_pool()
{
    return pool_;
}

DanmakuPrefab DanmakuPool::get_prefab(int id)
{
    return prefabs_[id];
}

void DanmakuPool::destroy_bullet(DanmakuData &danmaku)
{
    danmaku.active = false;
    this->count--;
}
