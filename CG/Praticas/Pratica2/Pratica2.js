let c = document.getElementById("canvas_ex1");
let ctx = c.getContext("2d");

ctx.fillStyle = "blue";
ctx.fillRect(0, 0, 100, 100)

ctx.beginPath();
ctx.arc(50, 50, 25, 0, 2 * Math.PI);
ctx.fillStyle = "yellow";
ctx.fill();
ctx.closePath();

c = document.getElementById("canvas_ex2");
ctx = c.getContext("2d");

ctx.beginPath();
ctx.moveTo(70,100);
ctx.quadraticCurveTo(0, 150, 70, 200);
ctx.quadraticCurveTo(40, 150, 70, 100);
ctx.fillStyle = "blue";
ctx.fill();
ctx.closePath();

c = document.getElementById("canvas_ex3");
ctx = c.getContext("2d");

ctx.rotate(45*Math.PI / 180);
ctx.translate(100,0);
ctx.fillStyle = "blue";
ctx.fillRect(0, 0, 50, 50);