import java.util.Scanner;
public class pattern {
  public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        System.out.println("Enter pattern number (1-7): ");
        int choice = sc.nextInt();

        switch (choice) {
            case 1:
                //  12345
                for (int i = 0; i < 2; i++) {
                    for (int j = 1; j <= 5; j++) {
                        System.out.print(j);
                    }
                    System.out.println();
                }
                break;

            case 2:
                //  ABCD, ABC, AB, A
                for (int i = 4; i >= 1; i--) {
                    for (char ch = 'A'; ch < 'A' + i; ch++) {
                        System.out.print(ch);
                    }
                    System.out.println();
                }
                break;

            case 3:
                //  A, AB, ABC, ABCD
                for (int i = 1; i <= 4; i++) {
                    for (char ch = 'A'; ch < 'A' + i; ch++) {
                        System.out.print(ch);
                    }
                    System.out.println();
                }
                break;

            case 4:
                //  1, 23, 456, 78910
                int num = 1;
                for (int i = 1; i <= 4; i++) {
                    for (int j = 1; j <= i; j++) {
                        System.out.print(num++);
                    }
                    System.out.println();
                }
                break;

            case 5:
                // 54321, 5432, ..., 5
                for (int i = 5; i >= 1; i--) {
                    for (int j = 5; j >= 6 - i; j--) {
                        System.out.print(j);
                    }
                    System.out.println();
                }
                break;

            case 6:
                // A, AB, ABC, ABCD)
                String[] patterns = {"A", "AB", "ABC", "ABCD"};
                for (int i = 0; i < patterns.length; i++) {
                    for (int j = 0; j <= i; j++) {
                        System.out.print(patterns[j] + "\t");
                    }
                    System.out.println();
                }
                break;
            case 7:
                for (int i = 1; i <= 5; i++) {
                    for (int j = 1; j <= 4; j++) {
                        if (i == 1 || i == 5 || j == 1 || j == 4) {
                            System.out.print("*");
                        } else {
                            System.out.print(" ");
                        }
                    }
                    System.out.println();
                }
                break;

            default:
                System.out.println("Invalid choice. Please enter number between 1-6.");
        }

        sc.close();
    }
}