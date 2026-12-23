def minimal_terminal():
    while True:
        num1 = input("> number1: ").strip()
        if num1.lower() in ['exit', 'quit']: break
        
        num2 = input("> number2: ").strip()
        if num2.lower() in ['exit', 'quit']: break

        # Convert to integers for comparison
        n1 = int(num1) if num1.isdigit() else 0
        n2 = int(num2) if num2.isdigit() else 0

        if n1 == 0 and n2 == 0:
            # Both zero - use all 13 chars for whatever
            content = "0"[:13].ljust(13)
            print(f"[{content}]")
        elif n1 == 0:
            # Only num2 is non-zero - use all 13 chars for num2
            content = num2[:12].ljust(12)
            print(f"[{content}j]")
        elif n2 == 0:
            # Only num1 is non-zero - use all 13 chars for num1
            content = num1[:13].ljust(13)
            print(f"[{content}]")
        else:
            # Both non-zero - use format "num1,num2" with comma
            content = f"{num1},{num2}"[:12].ljust(12)
            print(f"[{content}j]")

minimal_terminal()