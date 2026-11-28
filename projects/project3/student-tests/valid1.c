/* Restore a shadowed name and keep the outer loop active. */
int main() {
    int rounds;
    int total;
    char letter;

    rounds = 0;
    total = 0;
    letter = 'd';

    for (rounds = 0; rounds < 3; rounds++) {
        int step;
        step = 0;
        while (step < 2) {
            ++step;
            if (step == 1) continue;
            total = total + step;
        }
        if (rounds == 2) break;
    }

    {
        char rounds;
        rounds = 'z';
        --rounds;
    }

    total = total + rounds;
    ++rounds;
    letter--;
    return total;
}
