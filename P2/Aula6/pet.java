class Pet{
    protected String name;

    public Pet(String name)
    {
        this.name = name;
    }

    public void Speak(){
        System.out.println("Eu sou o " + name + " e sou o teu bicho preferido!");
    }
}