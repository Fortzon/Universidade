function repete(x, n)
{
    let array = [];
    for (let i = 0; i<n; i++)
    {
        array[i] = x;
    }
    return array;
}

function aleatorios(n)
{
    let array = [];
    for (let i = 0; i<n; i++)
    {
        array[i] = Math.floor(Math.random()*100);
    }
    return array;
}

function intervalos(a,b)
{
    let array = [];
    let count=0;
    if(b<a)
    {
        return array;
    }
    else{
        for (let i = a; a<=b; i++)
        {
            array[count] = i;
            count++;
        }
        return array;
    }
}


function linspace(a,b,n)
{
    let array = [];
    let dif = (b-a) / n;
    for (let i = 0; i<n; i++)
    {
        array[i] = a;
        a += dif;
    }
    return array;
}

function pares(x)
{
    let array = [];
    for (let i = 0; i<x.length; i++)
    {
        if(x[i] % 2 === 0)
        {
            array[i] = x[i];
        }
    }
    return array;
}

function positivos(x)
{
    let array = [];
    for (let i = 0; i<x.length; i++)
    {
        if(x[i] > 0)
        {
            array[i] = x[i];
        }
    }
    return array;
}

function limite_sup(x,a)
{
    let array = [];
    for (let i = 0; i<x.length; i++)
    {
        if(x[i] <= a)
        {
            array[i] = x[i];
        }
    }
    return array;
}


function filtro(f, x)
{
    let array = [];
    for (let i = 0; i<x.length; i++)
    {
        if(f(x[i]))
        {
            array[i] = x[i];
        }
    }
    return array;
}

// Todas as três alíneas são resolviveis com a nova função filtro, dependendo somente da função f que é enviada.

function dobro(x)
{
    let array = [];
    for (let i = 0; i<x.length; i++)
    {
        x[i] = x[i]*2;
        array[i] = x[i];
    }
    return array;
}

function quadrado(x)
{
    let array = [];
    for (let i = 0; i<x.length; i++)
    {
        x[i] = x[i]*x[i];
        array[i] = x[i];
    }
    return array;
}

function unicos(x)
{
    let array = [];
    let count = 0;
    for (let i = 0; i<x.length; i++)
    {
        for (let j = 0; j<x.length; j++)
        {
            if(x[i] === x[j]){
                break;
            }
            if(j = x.length--)
            {
                array[count] = x[j];
                count++;
            }
        }
    }
    return array;
}

function crescente(x)
{
    let array = [];
    for (let i = 0; i<x.length; i++)
    {
        for(let j = 0; j<x.length;i++)
        {
            if(array[j] > array[j++]){
                let temp = array[j];
                array[j] = array[j++];
                array[j++] = temp;
            }
        }
    }
}

function estender(x,n)
{
    let array = new Array(n);
    if(x.length >= n)
    {
        for (let i = 0; i<n; i++)
        {
            array[i] = x[i];
        }
    }
    else{
        for(let i = 0; i<x.length;i++)
        {
            array[i] = x[i];
        }
        for(let i = x.length; i<n; i++)
        {
            array[i] = 0;
        }
    }
    return array;
}

function mapa(f,x)
{
    let array = [];
    for(let i = 0; i<x.length; i++){
        array[i] = f(x[i])
    }
    return array;
}

function demonstrarImutabilidade(){
    let js = "javascript";

    js[0] = "J";

    js.toUpperCase();

    if(js === "javascript")
    {
        return js;
    }
}

// As funções dobro, quadrado, crescente, unicos são resolviveis com a nova função filtro, dependendo somente da função f que é enviada.

function inverte(x)
{
    let array = [];
    array = x.reverse();
    return array;
}

function cadeia(x,y){
    let array=[];
    array = x.concat(y);
    return array;
}


function cabeca(x,n){
    let array=[];
    for(let i = 0; i<n; i++)
    {
        array[i] = x[i];
    }
    return array;
}

function cauda(x,n){
    let array=[];
    for(let i = n; i<x.length; i++)
    {
        array[i] = x[i];
    }
    return array;
}

function ex2_D()
{
    let x = [1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,67,69,420];
    x=cadeia(cabeca(x,5),cauda(x,7));
}

function somar(x,y)
{
    let array = [];
    if(x.length === y.length)
    {
        for(let i = n; i<x.length; i++)
        {
            array[i] = x[i] + y[i];
        }
    }

    return array;
}

function emparelhar(x,y)
{
    let array = [];
    if(x.length === y.length)
    {
        for(let i = n; i<x.length; i++)
        {
            array[i] = "x:"+ x[i]+", y:" + y[i];
        }
    }

    return array;
}
// Não porque a função emparelhar recebe 2 arrays e não 1.

function conta(x)
{
    return x.length;
}

function somaArray(x)
{
    let soma = 0;

    for(let i = 0; i<x.length; i++)
    {
        soma = soma + x[i];
    }

    return soma;
}

function media(x)
{
    let soma = 0;

    for(let i = 0; i<x.length; i++)
    {
        soma = soma + x[i];
    }
    let media = soma / x.length;

    return media;
}

function max(x)
{
    let maior = -999999;
    for(let i = 0; i<x.length; i++)
    {
        if (x[i] > maior)
        {
            maior = x[i]
        }
    }

    return maior;
}

function min(x)
{
    let menor = 99999999;
    for(let i = 0; i<x.length; i++)
    {
        if (x[i] < menor)
        {
            menor = x[i]
        }
    }

    return menor;
}

function status(x)
{
    let somatorio = 0;
    let count = conta(x);
    let media = media(x);
    let min = min(x);
    let max = max(x);

    for (let i = 0; i<x.length; i++)
    {
        somatorio = somatorio + ((x[i]-media)**2);
    }

    let stdev = Math.sqrt((1/(count-1))*somatorio);

    return "count: " + count + ", mean:" + media + ", stdev: "+ stdev +", min: " + min +", max: "+ max;
}

let arrayTeste = [-1,-3,-5,0,1,2,3,4,5,6,7,8];

console.log(repete(4, 8));
console.log(aleatorios(8));
console.log(intervalos(4, 8));
console.log(linspace(0,1,3));
console.log(pares(arrayTeste));
console.log(limite_sup(arrayTeste,4));