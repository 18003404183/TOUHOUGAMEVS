print("正在加载lua脚本")

function wait(seconds)
    local timer = 0
    while timer < seconds do
        local dt = coroutine.yield()
        timer = timer + dt
    end
end

function boss_logic()
    print("boss出现了")
    wait(2.0)
    print("boss 发射弹幕")
end
