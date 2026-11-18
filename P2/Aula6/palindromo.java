class palindromo{
    private String text;
    private String reversedText;
    public palindromo(String text)
    {
        this.text = text;
        reversedText = "";
    }

    public void lowercase()
    {
        text = text.toLowerCase();
    }

    public void removeJunk()
    {
        text = text.replaceAll("[^a-zA-Z]", "");
    }

    public void reverse()
    {
        for(int i=0; i<text.length();i++){
            reversedText = text.charAt(i) + reversedText;
        }
    }

    public boolean compare()
    {
        if(text.equals(reversedText))
        {
            return true;
        }
        return false;
        
    }
}