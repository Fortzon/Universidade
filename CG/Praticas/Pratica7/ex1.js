const canvas = document.getElementById("tela");
const context = canvas.getContext("2d");
const group = new TWEEN.Group();
// Modelo com dois objetos independentes
const model = {
linear: { x: 10 },
nonlinear: { x: 10 },
elastic: { x: 80 },
bounce: { x: 10 }
};
// Tween 1: Movimento linear (velocidade constante)
const linear = new TWEEN.Tween(model.linear, group)
.to({ x: 430 }, 2000)
.easing(TWEEN.Easing.Linear.None)
.yoyo(true)
.repeat(Infinity)
.start();
// Tween 2: Movimento não-linear (acelera no início e trava no fim)
const quadratic = new TWEEN.Tween(model.nonlinear, group)
.to({ x: 430 }, 1000)
.easing(TWEEN.Easing.Quadratic.InOut)
.yoyo(true)
.repeat(Infinity)
.start();
// Tween 3: Elastic
const elastic = new TWEEN.Tween(model.elastic, group)
.to({ x: 360 }, 3000)
.easing(TWEEN.Easing.Elastic.Out)
.yoyo(true)
.repeat(Infinity)
.start();
// Tween 4: Bounce
const bounce = new TWEEN.Tween(model.bounce, group)
.to({ x: 430 }, 3000)
.easing(TWEEN.Easing.Bounce.Out)
.yoyo(true)
.repeat(Infinity)
.start();
function draw(ctx, mdl) {
ctx.clearRect(0, 0, canvas.width, canvas.height);
// Quadrado superior (Linear)
ctx.fillStyle = "crimson";
ctx.fillRect(mdl.linear.x, 40, 50, 50);
// Quadrado inferior (Quadratic.InOut)
ctx.fillStyle = "steelblue";
ctx.fillRect(mdl.nonlinear.x, 120, 50, 50);
// Quadrado verde (Elastic.out)
ctx.fillStyle = "green";
ctx.fillRect(mdl.elastic.x, 200, 50, 50);
// Quadrado roxo (Bounce.out)
ctx.fillStyle = "purple";
ctx.fillRect(mdl.bounce.x, 280, 50, 50);
}
const step = function (time) {
group.update(time);
draw(context, model);
requestAnimationFrame(step);
};
requestAnimationFrame(step);