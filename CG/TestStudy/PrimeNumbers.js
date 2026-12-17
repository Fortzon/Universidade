function primo(n) {
    let count=0;
    for(let i = 1; i<=n; i++)
    {
        if(n%i==0)
        {
            count++;
        }
    }
    if(count == 2 && n != 1 && n !=0)
    {
        return true;
    }
    else return false;
}

function primos(numeros) {
    let primos=[], count=0;
    for(let i = 0; i < numeros.length;i++)
    {
        if(primo(numeros[i]))
        {
            primos[count] = numeros[i];
            count++;
        }
    }
    return primos;
}