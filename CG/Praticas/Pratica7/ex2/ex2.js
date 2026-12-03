const canvas = document.getElementById("screen");
const context = canvas.getContext("2d");
const group = new TWEEN.Group();
// Modelo com dois objetos independentes
const model = {
manteiga: { x: 40, y: 40, size: 30, r: 220, g: 20, b: 60 }
};
// Tween 1: Movimento linear (velocidade constante)
const linear = new TWEEN.Tween(model.manteiga, group)
.to({ x: 400, y: 220, size: 80, r: 30, g: 144, b: 255  }, 2500)
.easing(TWEEN.Easing.Cubic.InOut)
.yoyo(true)
.repeat(Infinity)
.start();
function draw(ctx, mdl) {
ctx.clearRect(0, 0, canvas.width, canvas.height);
ctx.fillStyle = `rgb(${Math.round(mdl.r)}, ${Math.round(mdl.g)}, ${Math.round(mdl.b)})`;
ctx.fillRect(mdl.x, mdl.y, mdl.size, mdl.size);
}
const step = function (time) {
group.update(time);
draw(context, model.manteiga);
requestAnimationFrame(step);
};
requestAnimationFrame(step);