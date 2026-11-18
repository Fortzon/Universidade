class Cat extends Pet{

    public Cat(String name)
    {
        super(name);
    }

    public void Speak(){
        System.out.println("Eu sou o " + name + " e sou o teu bicho preferido!");
    }
}