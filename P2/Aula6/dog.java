class Dog extends Pet{
    private String favoriteObject;

    public Dog(String name, String favoriteObject)
    {
        super(name);
        this.favoriteObject = favoriteObject;
    }

    public void Speak(){
        System.out.println("Eu sou o " + name + " e sou o teu bicho preferido!");
    }

    public void fetch()
    {
        System.out.println("Manda outra vez o " + favoriteObject);
    }

}