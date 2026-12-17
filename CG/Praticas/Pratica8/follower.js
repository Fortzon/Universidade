function cart2polar(p) {
    return {
        a: Math.atan2(p.y, p.x),
        d: Math.hypot(p.x, p.y),
    };
}

function polar2cart(q) {
    return {
        x: q.d * Math.cos(q.a),
        y: q.d * Math.sin(q.a),
    };
}

function dir(p, q) {
    return { x: q.x - p.x, y: q.y - p.y };
}

function dist(p, q) {
    return Math.hypot(q.x - p.x, q.y - p.y);
}

function init_model() {
    const model = {
        age: 0,
        caught: false,
        leader: {
            pos: { x: 40, y: 128 },
            vel: { a: 0, d: 75 },
            turn_speed: 3.5,
            size: 16,
            color: "steelblue",
            action: 0,
        },
        follower: {
            pos: { x: 200, y: 128 },
            vel: { a: 0, d: 50 },
            max_speed: 65,
            size: 8,
            color: "crimson",
        },
        background: "lightgreen",
        width: 256,
        height: 256,
        action: 0,
    };

    document.addEventListener("keydown", (e) => {
        switch (e.key) {
            case "d":
            case "D":
                model.leader.action = 1; // RIGHT
                break;
            case "a":
            case "A":
                model.leader.action = 2; // LEFT
                break;
            case "r":
            case "R":
                model.action = 5;        // RESET
                break;
            default:
                model.leader.action = 0; // KEEP DIRECTION
                break;
        }
    });

    document.addEventListener("keyup", (e) => {
        if (["a", "A", "d", "D"].includes(e.key)) {
            model.leader.action = 0;
        }
    });

    model.start = performance.now();
    model.last_ts = model.start;
    model.update = update;
    return model;
}

function update(ts) {
    const dt = 0.001 * (ts - this.last_ts);
    this.last_ts = ts;

    // Reset (tecla R)
    if (this.action === 5) {
        this.age = 0;
        this.caught = false;
        this.leader.pos = { x: 40, y: 128 };
        this.leader.vel = { a: 0, d: 75 };
        this.leader.action = 0;
        this.follower.pos = { x: 200, y: 128 };
        this.follower.vel = { a: 0, d: 50 };
        this.action = 0;
        return;
    }

    if (this.caught) {
        return;
    }

    this.age += 1;

    // LEADER ("Volante" com A e D)
    switch (this.leader.action) {
        case 1: // RIGHT
            this.leader.vel.a += this.leader.turn_speed * dt;
            break;
        case 2: // LEFT
            this.leader.vel.a -= this.leader.turn_speed * dt;
            break;
        default: // KEEP DIRECTION
            break;
    }

    const leader_vel_cart = polar2cart(this.leader.vel);
    this.leader.pos.x += leader_vel_cart.x * dt;
    this.leader.pos.y += leader_vel_cart.y * dt;

    // Limites da área de jogo (wrap-around)
    if (this.leader.pos.x < 0) this.leader.pos.x += this.width;
    if (this.leader.pos.x > this.width) this.leader.pos.x -= this.width;
    if (this.leader.pos.y < 0) this.leader.pos.y += this.height;
    if (this.leader.pos.y > this.height) this.leader.pos.y -= this.height;

    // FOLLOWER (Rapidez proporcional à distância ao líder)
    const leader_center = {
        x: this.leader.pos.x + this.leader.size / 2,
        y: this.leader.pos.y + this.leader.size / 2,
    };
    const follow = this.follower.pos;
    const distance = dist(follow, leader_center);

    // Deteção de apanhada
    const hit_radius = (this.leader.size + this.follower.size) / 2;
    if (distance <= hit_radius) {
        this.caught = true;
        return;
    }

    const k = 1.5;
    const d = Math.min(k * distance, this.follower.max_speed);
    const a = Math.atan2(
        leader_center.y - follow.y,
        leader_center.x - follow.x
    );
    this.follower.vel = { a: a, d: d };

    const vel_cart = polar2cart(this.follower.vel);
    this.follower.pos.x += vel_cart.x * dt;
    this.follower.pos.y += vel_cart.y * dt;
}

function render_svg(m) {
    if (m.caught) {
        this.write(`APANHADO! Pontuação: ${m.age} | Prime R para reiniciar`);
    } else {
        this.write(`TEMPO: ${m.age}`);
    }

    // Background
    this.bg.setAttribute("x", 0);
    this.bg.setAttribute("y", 0);
    this.bg.setAttribute("width", m.width);
    this.bg.setAttribute("height", m.height);
    this.bg.setAttribute("fill", m.background);

    // Leader (<rect>)
    this.leader.setAttribute("x", m.leader.pos.x);
    this.leader.setAttribute("y", m.leader.pos.y);
    this.leader.setAttribute("width", m.leader.size);
    this.leader.setAttribute("height", m.leader.size);
    this.leader.setAttribute("fill", m.caught ? "gold" : m.leader.color);

    // Follower (<circle>)
    this.follower.setAttribute("cx", m.follower.pos.x);
    this.follower.setAttribute("cy", m.follower.pos.y);
    this.follower.setAttribute("r", m.follower.size / 2);
    this.follower.setAttribute("fill", m.follower.color);
}

function main(target_svg, target_terminal) {
    const model = init_model();
    const svg = document.getElementById(target_svg);
    svg.setAttribute("width", model.width);
    svg.setAttribute("height", model.height);

    const terminal = document.getElementById(target_terminal);
    const view = {
        bg: document.getElementById("svg:background"),
        leader: document.getElementById("svg:leader"),
        follower: document.getElementById("svg:follower"),
        write: (text) => {
            if (terminal) terminal.textContent = text;
        },
        render: render_svg,
    };

    const step = function (ts) {
        model.update(ts);
        view.render(model);
        requestAnimationFrame(step);
    };

    requestAnimationFrame(step);
}

main("svg:canvas", "terminal");