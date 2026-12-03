const canvas = document.getElementById("screen");
const context = canvas.getContext("2d");
const group = new TWEEN.Group();
// Modelo com dois objetos independentes
const model = {x: 20, count: 0, time: 0, elapsed: 0};
const start_time = performance.now();
let last_time = performance.now();

function animation_step(timestamp){
    model.elapsed = timestamp - last_time;
    last_time = timestamp;
    model.time = timestamp - start_time;
    model.count += 1;
    const fps = model.elapsed > 0 ? 1000 / model.elapsed : 0;
    const dt = Math.min(model.elapsed, 50);
    model.x += 0.15 * dt;
    const radius = 50;
    if (model.x - radius > canvas.width) {
        model.x = 20;
    }

    context.clearRect(0, 0, canvas.width, canvas.height);
    context.fillStyle = "black";
    context.fillText(`Fotogramas: ${model.count}`, 10, 25);
    context.fillText(`Tempo decorrido: ${(model.time / 1000).toFixed(2)} s`, 10, 50);
    context.fillText(`FPS: ${fps.toFixed(1)}`, 10, 75);

    context.beginPath();
    context.arc(model.x, canvas.height / 2, radius, 0, 2*Math.PI);
    context.fillStyle = "purple";
    context.fill()

    requestAnimationFrame(animation_step);
}

requestAnimationFrame(animation_step);