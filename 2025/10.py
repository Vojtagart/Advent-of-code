import z3

ans = 0

while True:
    try:
        line = input().split(' ')
        volts = line[-1].strip('{}\r\n').split(',')
        butts = [x.strip('()').split(',') for x in line[1:-1]]
        solver = z3.Optimize()
        vars = z3.Ints(f"b{i}" for i in range(len(butts)))
        for var in vars:
            solver.add(var >= 0)
        for i, volt in enumerate(volts):
            eq = 0
            for j, butt in enumerate(butts):
                if str(i) in butt:
                    eq += vars[j]
            solver.add(eq == volt)
        solver.minimize(sum(vars))
        solver.check()
        ans += solver.model().eval(sum(vars)).as_long()
    except EOFError:
        break

print(ans)