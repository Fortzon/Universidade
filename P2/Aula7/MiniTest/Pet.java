class Pet{
    protected String name;
    protected char species;

    public Pet(String name, char species)
    {
        this.name = name;
        this.species = species;
    }

    public String getName()
    {
        return name;
    }

    public char getSpecies()
    {
        return species;
    }

    public String toString(){
        return species + " " + name;
    }
}